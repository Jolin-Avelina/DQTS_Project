#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#ifdef _WIN32
  #include <windows.h>
  static void sleep_ms(int ms) { Sleep((DWORD)ms); }
  static void enable_ansi(void) {
      HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
      DWORD mode = 0;
      if (GetConsoleMode(h, &mode))
          SetConsoleMode(h, mode | 0x0004);
      SetConsoleOutputCP(65001);
  }
#else
  #include <unistd.h>
  static void sleep_ms(int ms) { usleep((useconds_t)ms * 1000); }
  static void enable_ansi(void) {}
#endif

#define INITIAL_QUANTUM 100    
#define LOW_UTIL        40.0   
#define HIGH_UTIL       80.0   
#define STEP            0.20
#define MIN_QUANTUM     10    
#define MAX_QUANTUM     500
#define DEFAULT_CS      2     

#define MAX_P 16
#define MAX_B 24

enum { B_CPU = 0, B_IO = 1 };
enum State { S_NEW, S_READY, S_RUNNING, S_WAITING, S_TERMINATED };
static const char *STATE_NAME[] = { "NEW", "READY", "RUNNING", "WAITING", "TERMINATED" };
static const char *STATE_COLOR[] = { "\033[2m", "\033[33m", "\033[32m", "\033[36m", "\033[2m" };

typedef struct {
    char pid[8];
    char kind[12];                 
    int  nb;                     
    int  type[MAX_B];              
    int  ms[MAX_B];
    int  idx, left, cpu_left;    
    enum State state;
    int  ready_since, io_done, wait, first_run, finish;
} Proc;

static void add_burst(Proc *p, int type, int ms) {
    p->type[p->nb] = type;
    p->ms[p->nb] = ms;
    p->nb++;
}

static void make_proc(Proc *p, const char *pid, const char *kind,
                      const int *cpu, int ncpu, const int *io) {
    memset(p, 0, sizeof *p);
    snprintf(p->pid, sizeof p->pid, "%s", pid);
    snprintf(p->kind, sizeof p->kind, "%s", kind);
    for (int i = 0; i < ncpu; i++) {
        add_burst(p, B_CPU, cpu[i]);
        if (i < ncpu - 1) add_burst(p, B_IO, io[i]);
    }
}

static int total_of(const Proc *p, int type) {
    int s = 0;
    for (int i = 0; i < p->nb; i++) if (p->type[i] == type) s += p->ms[i];
    return s;
}

static int sample_processes(Proc *p) {
    int c1[] = {600, 500, 400}, i1[] = {20, 20};
    int c2[] = {20, 20, 20, 20, 20, 20}, i2[] = {150, 150, 150, 150, 150};
    int c3[] = {150, 120, 150, 100}, i3[] = {80, 60, 70};
    int c4[] = {450, 350, 300}, i4[] = {30, 30};
    int c5[] = {30, 25, 30, 25, 30}, i5[] = {120, 100, 120, 100};
    int c6[] = {200, 80, 200, 80}, i6[] = {100, 40, 100};
    make_proc(&p[0], "P1", "CPU-bound", c1, 3, i1);
    make_proc(&p[1], "P2", "I/O-bound", c2, 6, i2);
    make_proc(&p[2], "P3", "Mixed",     c3, 4, i3);
    make_proc(&p[3], "P4", "CPU-bound", c4, 3, i4);
    make_proc(&p[4], "P5", "I/O-bound", c5, 5, i5);
    make_proc(&p[5], "P6", "Mixed",     c6, 4, i6);
    return 6;
}

static unsigned long long rng_state = 42;
static unsigned rnd_u(void) {
    rng_state ^= rng_state << 13; rng_state ^= rng_state >> 7; rng_state ^= rng_state << 17;
    return (unsigned)(rng_state >> 11);
}
static int rnd(int lo, int hi) { return lo + (int)(rnd_u() % (unsigned)(hi - lo + 1)); }

static int random_workload(Proc *p, int n) {
    for (int i = 0; i < n; i++) {
        int cpu[MAX_B], io[MAX_B], k;
        const char *kind;
        char pid[8];
        snprintf(pid, sizeof pid, "P%d", i + 1);
        switch (rnd(0, 2)) {
        case 0:  kind = "CPU-bound"; k = rnd(2, 4);
                 for (int j = 0; j < k; j++) { cpu[j] = rnd(200, 800); io[j] = rnd(10, 40); } break;
        case 1:  kind = "I/O-bound"; k = rnd(5, 10);
                 for (int j = 0; j < k; j++) { cpu[j] = rnd(5, 40);   io[j] = rnd(50, 200); } break;
        default: kind = "Mixed";     k = rnd(3, 6);
                 for (int j = 0; j < k; j++) { cpu[j] = rnd(50, 250); io[j] = rnd(40, 120); } break;
        }
        make_proc(&p[i], pid, kind, cpu, k, io);
    }
    return n;
}

typedef struct {
    char name[24];
    int  dynamic;       
    int  quantum;
    int  prev;         
} Policy;

static void policy_init(Policy *pol, int dynamic, int q) {
    pol->dynamic = dynamic; pol->quantum = q; pol->prev = -1;
    if (dynamic) snprintf(pol->name, sizeof pol->name, "DQTS");
    else         snprintf(pol->name, sizeof pol->name, "RR (q=%d)", q);
}

static double policy_update(Policy *pol, int ran, int q_used, char *note, size_t nsz) {
    double util = 100.0 * ran / q_used;       
    if (!pol->dynamic) {
        snprintf(note, nsz, "no change (fixed quantum)");
        return util;
    }
    int old = pol->quantum;
    double raw = old;
    const char *why;
    char buf[64];
    if (util < LOW_UTIL) {
        raw = old * (1.0 + STEP);
        snprintf(buf, sizeof buf, "+20%%  (usage %.0f%% < 40%%: low)", util);
    } else if (util > HIGH_UTIL) {
        raw = old * (1.0 - STEP);
        snprintf(buf, sizeof buf, "-20%%  (usage %.0f%% > 80%%: high)", util);
    } else {
        snprintf(buf, sizeof buf, " 0%%   (usage %.0f%% in 40-80%%: OK)", util);
    }
    why = buf;
    int rounded = (int)(raw + 0.5);
    int clamped = rounded < MIN_QUANTUM ? MIN_QUANTUM : (rounded > MAX_QUANTUM ? MAX_QUANTUM : rounded);
    snprintf(note, nsz, "%s   %d -> %d ms%s", why, old, clamped,
             clamped != rounded ? "  [at limit]" : "");
    pol->prev = old;
    pol->quantum = clamped;
    return util;
}

typedef struct {
    char   name[24];
    double avg_wait, avg_turnaround, avg_response;
    double makespan, cpu_util, switches, throughput;
} Metrics;

typedef struct {               
    Proc p[MAX_P];
    int  n;
    int  queue[MAX_P + 1], qhead, qcnt;
} Sim;

static void q_push(Sim *s, int i) { s->queue[(s->qhead + s->qcnt++) % (MAX_P + 1)] = i; }
static int  q_pop(Sim *s) {
    int i = s->queue[s->qhead];
    s->qhead = (s->qhead + 1) % (MAX_P + 1);
    s->qcnt--;
    return i;
}

static void release_io(Sim *s, int now) {
    for (;;) {
        int best = -1;
        for (int i = 0; i < s->n; i++)
            if (s->p[i].state == S_WAITING && s->p[i].io_done <= now &&
                (best < 0 || s->p[i].io_done < s->p[best].io_done))
                best = i;
        if (best < 0) return;
        s->p[best].state = S_READY;
        s->p[best].ready_since = s->p[best].io_done;
        q_push(s, best);
    }
}

#define RST "\033[0m"
#define BOLD "\033[1m"
#define DIM "\033[2m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"

static void print_bar(double pct, int width, const char *color) {
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    int filled = (int)(width * pct / 100.0 + 0.5);
    printf("%s", color);
    for (int i = 0; i < filled; i++) printf("\xE2\x96\x88");         
    printf(RST DIM);
    for (int i = filled; i < width; i++) printf("\xE2\x96\x91");     
    printf(RST);
}

static void hline(void) {
    printf(BLUE);
    for (int i = 0; i < 82; i++) printf("\xE2\x95\x90");            
    printf(RST "\033[K\n");
}

enum { PH_RUN, PH_END, PH_DONE };

static void display_init(void) { enable_ansi(); printf("\033[?25l\033[2J"); }
static void display_close(void) { printf("\033[?25h\n"); fflush(stdout); }

static void render(const Proc *init, int n, const Sim *s, const Policy *pol,
                   int t, int slice, int phase, int running,
                   int has_util, double util, const char *adjust,
                   int busy, int switches) {
    printf("\033[H");
    hline();
    printf(BOLD " DYNAMIC QUANTUM TIME-SHARING (DQTS) SIMULATOR" RST
           "      Clock: " BOLD "%5d ms" RST "   Slice #%d\033[K\n", t, slice);
    hline();

    /* initial sample processes */
    printf(BOLD " INITIAL PROCESSES" RST "\033[K\n");
    printf(DIM "  %-4s %-10s %16s %10s %12s" RST "\033[K\n",
           "PID", "Type", "CPU burst total", "I/O total", "#CPU bursts");
    for (int i = 0; i < n; i++) {
        int ncpu = 0;
        for (int b = 0; b < init[i].nb; b++) ncpu += init[i].type[b] == B_CPU;
        printf("  %-4s %-10s %13d ms %7d ms %12d\033[K\n", init[i].pid, init[i].kind,
               total_of(&init[i], B_CPU), total_of(&init[i], B_IO), ncpu);
    }
    printf("\033[K\n");

    /* scheduler panel */
    const char *ucol = !has_util ? DIM : (util < LOW_UTIL ? YELLOW : (util > HIGH_UTIL ? RED : GREEN));
    printf(BOLD " SCHEDULER" RST "\033[K\n");
    printf("  Current Quantum    : " BOLD "%d ms" RST "\033[K\n", pol->quantum);
    if (pol->prev < 0) printf("  Previous Quantum   : -\033[K\n");
    else               printf("  Previous Quantum   : %d ms\033[K\n", pol->prev);
    if (!has_util) printf("  CPU Utilization    : -\033[K\n");
    else {
        printf("  CPU Utilization    : %5.1f%%  ", util);
        print_bar(util, 24, ucol);
        printf("   (last slice)\033[K\n");
    }
    printf("  Quantum Adjustment : %s\033[K\n", adjust);
    if (phase == PH_RUN && running >= 0)
        printf("  Now running        : " GREEN "%s (%s)" RST "  for up to %d ms\033[K\n",
               s->p[running].pid, s->p[running].kind, pol->quantum);
    else if (phase == PH_DONE)
        printf("  Now running        : " BOLD "-- all processes finished --" RST "\033[K\n");
    else
        printf("  Last slice         : %s finished its slice\033[K\n",
               running >= 0 ? s->p[running].pid : "-");
    printf("  Ready queue        : ");
    if (s->qcnt == 0) printf("(empty)");
    for (int k = 0; k < s->qcnt; k++)
        printf("%s%s", k ? " -> " : "", s->p[s->queue[(s->qhead + k) % (MAX_P + 1)]].pid);
    printf("\033[K\n");
    printf("  Overall CPU busy   : %5.1f%%     Context switches: %d\033[K\n",
           t ? 100.0 * busy / t : 0.0, switches);
    printf("\033[K\n");

    /* live process table */
    printf(BOLD " PROCESS STATES" RST "\033[K\n");
    printf(DIM "  %-4s %-10s %10s %10s %-11s %6s  Progress" RST "\033[K\n",
           "PID", "Type", "Burst(CPU)", "Remaining", "State", "Wait");
    for (int i = 0; i < s->n; i++) {
        const Proc *p = &s->p[i];
        int tot = total_of(p, B_CPU);
        double pct = 100.0 * (tot - p->cpu_left) / tot;
        printf("  %-4s %-10s %8dms %8dms %s%-11s" RST " %4dms  ", p->pid, p->kind, tot,
               p->cpu_left, STATE_COLOR[p->state], STATE_NAME[p->state], p->wait);
        print_bar(pct, 16, BLUE);
        printf(" %3.0f%%\033[K\n", pct);
    }
    hline();
    printf("\033[J");
    fflush(stdout);
}

static Metrics simulate(const Proc *init, int n, Policy *pol, int cs_cost,
                        int animate, double delay) {
    static Sim s;
    memset(&s, 0, sizeof s);
    s.n = n;
    memcpy(s.p, init, (size_t)n * sizeof(Proc));

    int t = 0, busy = 0, switches = 0, slice = 0;
    int has_util = 0;
    double util = 0;
    char adjust[128] = "none yet";

    for (int i = 0; i < n; i++) {
        Proc *p = &s.p[i];
        p->idx = 0; p->left = p->ms[0]; p->cpu_left = total_of(p, B_CPU);
        p->state = S_READY; p->ready_since = 0; p->wait = 0;
        p->first_run = -1; p->finish = 0;
        q_push(&s, i);
    }

    for (;;) {
        release_io(&s, t);
        if (s.qcnt == 0) {
            int mn = INT_MAX, any = 0;
            for (int i = 0; i < n; i++)
                if (s.p[i].state == S_WAITING) { any = 1; if (s.p[i].io_done < mn) mn = s.p[i].io_done; }
            if (!any) break;
            t = mn;                   
            continue;
        }

        int i = q_pop(&s);
        Proc *p = &s.p[i];
        p->wait += t - p->ready_since;
        if (p->first_run < 0) p->first_run = t;
        p->state = S_RUNNING;
        int q = pol->quantum;
        int ran = p->left < q ? p->left : q;
        slice++; switches++;

        if (animate) {
            render(init, n, &s, pol, t, slice, PH_RUN, i, has_util, util, adjust, busy, switches);
            int ms = (int)(ran * delay * 10.0);
            sleep_ms(ms < 20 ? 20 : ms);
        }

        t += ran; busy += ran;
        p->left -= ran; p->cpu_left -= ran;
        util = policy_update(pol, ran, q, adjust, sizeof adjust);  
        has_util = 1;
        release_io(&s, t);

        if (p->left == 0) {              
            p->idx++;
            if (p->idx >= p->nb) { p->state = S_TERMINATED; p->finish = t; }
            else {                           /* go do I/O */
                p->state = S_WAITING;
                p->io_done = t + p->ms[p->idx];
                p->idx++;
                p->left = p->ms[p->idx];
            }
        } else {      
            p->state = S_READY;
            p->ready_since = t;
            q_push(&s, i);
        }

        if (animate) {
            render(init, n, &s, pol, t, slice, PH_END, i, has_util, util, adjust, busy, switches);
            sleep_ms((int)(delay * 500.0));
        }

        int alive = 0;
        for (int k = 0; k < n; k++) alive |= s.p[k].state != S_TERMINATED;
        if (alive) t += cs_cost;
    }

    if (animate)
        render(init, n, &s, pol, t, slice, PH_DONE, -1, has_util, util, adjust, busy, switches);

    Metrics m;
    memset(&m, 0, sizeof m);
    snprintf(m.name, sizeof m.name, "%s", pol->name);
    for (int i = 0; i < n; i++) {
        m.avg_wait       += (double)s.p[i].wait / n;
        m.avg_turnaround += (double)s.p[i].finish / n;
        m.avg_response   += (double)s.p[i].first_run / n;
    }
    m.makespan   = t;
    m.cpu_util   = 100.0 * busy / t;
    m.switches   = switches;
    m.throughput = 1000.0 * n / t;
    return m;
}

#define NPOL 4
static void make_policies(Policy *pols) {
    policy_init(&pols[0], 1, INITIAL_QUANTUM);
    policy_init(&pols[1], 0, 50);
    policy_init(&pols[2], 0, 100);
    policy_init(&pols[3], 0, 200);
}

static void print_table(const Metrics *m, int k, const char *title) {
    printf("\n%s\n", title);
    printf("%-12s %10s %10s %10s %10s %8s %10s %10s\n", "Scheduler", "AvgWait", "AvgTurn",
           "AvgResp", "Makespan", "CPU%", "CtxSw", "Thru(p/s)");
    for (int i = 0; i < 88; i++) putchar('-');
    putchar('\n');
    for (int i = 0; i < k; i++)
        printf("%-12s %10.1f %10.1f %10.1f %10.1f %8.1f %10.1f %10.2f\n", m[i].name,
               m[i].avg_wait, m[i].avg_turnaround, m[i].avg_response, m[i].makespan,
               m[i].cpu_util, m[i].switches, m[i].throughput);
}

static void compare_on(const Proc *procs, int n, int cs, Metrics *out) {
    Policy pols[NPOL];
    make_policies(pols);
    for (int i = 0; i < NPOL; i++) out[i] = simulate(procs, n, &pols[i], cs, 0, 0);
}

static void benchmark(int runs, int cs) {
    Metrics avg[NPOL], cur[NPOL];
    memset(avg, 0, sizeof avg);
    int win_wait = 0, win_turn = 0, win_resp = 0;
    rng_state = 42;
    for (int r = 0; r < runs; r++) {
        Proc procs[MAX_P];
        int n = random_workload(procs, 8);
        compare_on(procs, n, cs, cur);
        for (int i = 0; i < NPOL; i++) {
            memcpy(avg[i].name, cur[i].name, sizeof avg[i].name);
            avg[i].avg_wait       += cur[i].avg_wait / runs;
            avg[i].avg_turnaround += cur[i].avg_turnaround / runs;
            avg[i].avg_response   += cur[i].avg_response / runs;
            avg[i].makespan       += cur[i].makespan / runs;
            avg[i].cpu_util       += cur[i].cpu_util / runs;
            avg[i].switches       += cur[i].switches / runs;
            avg[i].throughput     += cur[i].throughput / runs;
        }
        win_wait += cur[0].avg_wait < cur[2].avg_wait;       
        win_turn += cur[0].avg_turnaround < cur[2].avg_turnaround;
        win_resp += cur[0].avg_response < cur[2].avg_response;
    }
    char title[128];
    snprintf(title, sizeof title,
             "AVERAGE over %d random workloads (8 processes each, context switch = %d ms)", runs, cs);
    print_table(avg, NPOL, title);
    printf("\nDQTS beat RR(q=100) in: avg_wait %d/%d (%.0f%%), avg_turnaround %d/%d (%.0f%%), "
           "avg_response %d/%d (%.0f%%)\n",
           win_wait, runs, 100.0 * win_wait / runs, win_turn, runs, 100.0 * win_turn / runs,
           win_resp, runs, 100.0 * win_resp / runs);
}

int main(int argc, char **argv) {
    double delay = 0.15;
    int cs = DEFAULT_CS, anim = 1, bench = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--delay") && i + 1 < argc)      delay = atof(argv[++i]);
        else if (!strcmp(argv[i], "--cs") && i + 1 < argc)    cs = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--no-anim"))               anim = 0;
        else if (!strcmp(argv[i], "--benchmark") && i + 1 < argc) bench = atoi(argv[++i]);
        else {
            fprintf(stderr, "usage: %s [--delay sec] [--cs ms] [--no-anim] [--benchmark N]\n", argv[0]);
            return 1;
        }
    }

    if (bench > 0) { benchmark(bench, cs); return 0; }

    Proc procs[MAX_P];
    int n = sample_processes(procs);

    if (anim) {
        Policy dq;
        policy_init(&dq, 1, INITIAL_QUANTUM);
        display_init();
        simulate(procs, n, &dq, cs, 1, delay);
        display_close();
    }
    Metrics res[NPOL];
    compare_on(procs, n, cs, res);
    char title[96];
    snprintf(title, sizeof title, "RESULTS on the sample workload (context switch = %d ms)", cs);
    print_table(res, NPOL, title);
    return 0;
}
