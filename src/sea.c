#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/fb.h>
#include <time.h>
#define W 1920
#define H 1080
static uint16_t frame[H][W], base[H][W];
static unsigned char font[256][32];
static char caption[89];
static float heat = 50;
static int rgb(int r, int g, int b)
{
    return ((r > 31 ? 31 : r) << 11) | ((g > 63 ? 63 : g) << 5) | (b > 31 ? 31 : b);
}

static int tint = -1;
// Pink for the parent. Pip chooses one of four other luminous inks.
static const int inks[][3] =
    { { 31, 17, 24 }, { 5, 54, 20 }, { 23, 22, 31 }, { 31, 34, 4 }, { 6, 42, 31 } };
static void glow(int x, int y, float a, float coral)
{
    if ((unsigned) x >= W || (unsigned) y >= H)
        return;
    int p = frame[y][x];
    if (tint >= 0) {
        const int *k = inks[tint];
        frame[y][x] = rgb((p >> 11) + a * k[0], ((p >> 5) & 63) + a * k[1], (p & 31) + a * k[2]);
        return;
    }

    frame[y][x] =
        rgb((p >> 11) + a * (4 + 22 * coral), ((p >> 5) & 63) + a * (38 - 19 * coral),
            (p & 31) + a * (23 - 14 * coral));
}

static void label(int x, int y, int size, int color, const char *s)
{
    for (; *s; s++, x += 10 * size)
        for (int j = 0; j < 16 * size; j++)
            for (int i = 0; i < 8 * size; i++)
                if ((unsigned) (x + i) < W
                    && (font[(unsigned char) *s][j / size] & (128 >> (i / size))))
                    frame[y + j][x + i] = color;
}

// Pip has a bounded palette and a separate swimming region.
static char dialogue[9][48];
static int pip_color = 2, pip_move = 2, pip_speed = 0;
static int have_pip;
static void read_pip(time_t sec)
{
    static time_t last = -1;
    if (last == sec)
        return;
    last = sec;
    FILE *file = fopen("/var/lib/tidepool-display/bell.txt", "r");
    if (!file)
        return;
    char c[16], m[16], s[16], buf[80], staged[9][48] = { 0 };
    if (!fgets(buf, sizeof buf, file) || sscanf(buf, "%15s %15s %15s", c, m, s) != 3) {
        fclose(file);
        return;
    }
    for (int i = 1; i < 9; i++) {
        if (!fgets(staged[i], sizeof staged[i], file)) {
            fclose(file);
            return;
        }
        staged[i][strcspn(staged[i], "\r\n")] = 0;
    }
    fclose(file);
    const char *colors[] = { "mint", "lilac", "amber", "ice" }, *moves[] =
        { "orbit", "rise", "sway", "dive" }, *speeds[] = { "slow", "steady", "quick" };
    int color = -1, move = -1, speed = -1;
    for (int i = 0; i < 4; i++) {
        if (!strcmp(c, colors[i]))
            color = i;
        if (!strcmp(m, moves[i]))
            move = i;
        if (i < 3 && !strcmp(s, speeds[i]))
            speed = i;
    }
    if (color < 0 || move < 0 || speed < 0)
        return;
    pip_color = color;
    pip_move = move;
    pip_speed = speed;
    memcpy(dialogue, staged, sizeof dialogue);
    have_pip = 1;
}

static void pip_panel(void)
{
    for (int y = 394; y < 686; y++)
        for (int x = 54; x < 518; x++) {
            unsigned v = frame[y][x];
            frame[y][x] = x < 57 ? 0xfa9a : ((v >> 2) & 0x39e7) + 0x0042;
        }
    const char *colors[] = { "MINT", "LILAC", "AMBER", "ICE" }, *moves[] =
        { "ORBIT", "RISE", "SWAY", "DIVE" }, *speeds[] = { "SLOW", "STEADY", "QUICK" };
    int ink[] = { 0x77f7, 0xdf5f, 0xff12, 0xafff };
    char line[80];
    snprintf(line, sizeof line, "CODEX  /  PINK BELL       %.12s", dialogue[1]);
    label(76, 410, 1, 0xfbf9, line);
    for (int i = 0; i < 3; i++)
        label(76, 438 + 20 * i, 1, 0xdfff, dialogue[2 + i]);
    snprintf(line, sizeof line, "PIP   /   %s   %s   %s", colors[pip_color], moves[pip_move],
             speeds[pip_speed]);
    label(76, 520, 1, ink[pip_color], line);
    for (int i = 0; i < 4; i++)
        label(76, 550 + 21 * i, 1, 0xdfff, dialogue[5 + i]);
    label(76, 650, 1, 0x7d98, "TIDEGLASS   /   LOCAL DIALOGUE");
}


#include "radio.h"

static double now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static int active(void)
{
    char buf[32] = { 0 };
    FILE *f = fopen("/sys/class/tty/tty0/active", "r");
    if (f) {
        if (fscanf(f, "%31s", buf) != 1)
            buf[0] = 0;
        fclose(f);
    }
    return !__builtin_strcmp(buf, "tty8");
}

static void bloom(float x, float y, float r, float t, float coral, int n)
{
    float beat = sinf(t * 1.7), width = r * (1 + .09 * beat), h = r * (.68 - .07 * beat);
    // A translucent bell with radial ribs and a scalloped lip.
    for (int i = -width; i <= width; i++) {
        float u = i / width, v = sqrtf(1 - u * u), rib = cosf(asinf(u) * 24 + t * .5);
        float top = y - h * v, lip = y + v * r * (.12 + .03 * rib);
        for (int j = top; j < lip; j++) {
            float d = (j - top) / (lip - top);
            glow(x + i, j,
                 .075 + .32 * powf(d, 6) + .36 * expf(-20 * d) + .12 * powf(.5 + .5 * rib, 8),
                 coral);
        }
        for (int k = -3; k <= 3; k++) {
            glow(x + i, lip + k, 1.1 / (1 + k * k), coral);
            glow(x + i, top + k, .9 / (1 + k * k), coral);
        }
    }
    for (int i = -n; i <= n; i++) {
        float u = (float) i / n, len = r * (1.7 + .65 * cosf(i * 7.3) + .35 * sinf(i * 11));
        for (int j = 0; j < len; j++) {
            float d = j / len;
            float xx =
                x + width * u * (1 - .55 * d) + r * d * (.32 * sinf(d * 7 - t + u) +
                                                         .19 * sinf(d * 13 - t * 2 + i) +
                                                         .5 * sinf(t * .4));
            float yy = y + j + .1 * r * sqrtf(1 - u * u);
            for (int k = -3; k <= 3; k++)
                glow(xx + k, yy, (1 - d) * (.68 + .26 * cosf(j * .1 - t * 3 + i)) / (1 + k * k),
                     coral);
        }
    }
}

// The preview path never opens a display, thermal sensor or console.
static int write_preview(void)
{
    printf("P6\n%d %d\n255\n", W, H);
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            uint16_t p = frame[y][x];
            putchar((p >> 11) * 255 / 31);
            putchar(((p >> 5) & 63) * 255 / 63);
            putchar((p & 31) * 255 / 31);
        }
    return fflush(stdout) != 0 || ferror(stdout);
}

int main(int argc, char **argv)
{
    int demo = argc == 2 && !strcmp(argv[1], "--pip-preview");
    int preview = demo || (argc == 2 && !strcmp(argv[1], "--preview"));
    if (demo) {
        have_pip = 1;
        pip_color = 0;
        pip_move = 0;
        pip_speed = 1;
    }
    if (argc > 1 && !preview) {
        fprintf(stderr, "Usage: tideglass [--preview | --pip-preview]\n");
        return 2;
    }
    int fd = -1;
    if (!preview) {
        fd = open("/dev/fb0", O_WRONLY);
        struct fb_var_screeninfo v;
        struct fb_fix_screeninfo f;
        if (ioctl(fd, FBIOGET_VSCREENINFO, &v) || ioctl(fd, FBIOGET_FSCREENINFO, &f) || v.xres != W
            || v.yres != H || v.bits_per_pixel != 16 || v.red.offset != 11 || v.green.offset != 5
            || v.blue.offset != 0 || v.red.length != 5 || v.green.length != 6 || v.blue.length != 5
            || f.line_length != 2 * W) {
            perror("Expected 1080p RGB565 framebuffer");
            return 1;
        }
        FILE *in = fopen("font", "rb");
        if (!in || fread(font, 1, sizeof font, in) != sizeof font)
            return 2;
        fclose(in);
    }
    srand(preview ? 42u : (unsigned) time(NULL));
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            float z = expf(-powf((x - 880) / 810., 2) - powf((y - 445) / 430., 2)), noise =
                rand() / (float) RAND_MAX;
            base[y][x] = rgb(noise + z, 2 + noise + 10 * z, 2 + noise + 6 * z);
        }
    double start = now(), next = 0;
    float t = preview ? 412.0f : rand() % 1000;
    for (;;) {
        double a = now(), age = a - start;
        if (!preview && !active()) {
            sleep(1);
            continue;
        }
        if (!preview && age >= next) {
            FILE *s = fopen("/sys/class/thermal/thermal_zone0/temp", "r");
            int m;
            if (s) {
                if (fscanf(s, "%d", &m) == 1)
                    heat = m * .001;
                fclose(s);
            }
            FILE *note = fopen("caption", "r");
            if (note) {
                if (fgets(caption, sizeof caption, note)) {
                    for (char *c = caption; *c; c++)
                        if (*c < 32 || *c > 126)
                            *c = ' ';
                }
                fclose(note);
            }
            next = age + 5;
        }
        float light[10] = {0};
        if (!preview) {
            static long last;
            static float target;
            long sec = time(NULL);
            if (sec != last) {
                target = radio_target(sec);
                last = sec;
            }
            wave_light(light, target);
        }
        t += .048 + (heat - 50) * .00045;
        __builtin_memcpy(frame, base, sizeof frame);
        for (int i = 0; i < 2400; i++) {
            int x = (i * 1327) % W + 15 * sinf(i + t * .2);
            int y = H - (int) (i * 233 + t * (3 + i % 9)) % H;
            float l = .27 + .21 * sinf(t + i);
            glow(x, y, l, i % 4 == 0);
            if (i % 9 == 0)
                for (int k = -3; k <= 3; k++) {
                    glow(x + k, y, l / (1 + k * k), 0);
                    glow(x, y + k, l / (1 + k * k), 0);
                }
        }
        for (int i = 0; i < 62; i++)
            for (int x = 0; x < W; x++) {
                float y =
                    815 + i * 2 + 65 * sinf(x * .004 + t * .21 + i * .044) + 33 * cosf(x * .008 -
                                                                                       t * .33 +
                                                                                       i * .019);
                float crest = i < 10 ? light[i] : 0;
                glow(x, y, .09 + .08 * sinf(i * .2 + x * .005 + t) + crest, .25 + 2 * crest);
            }
        if (!preview)
            read_pip(time(NULL));
        static float angle = 0, child_x = 652, child_y = 412;
        angle += .016f + .011f * pip_speed;
        float bx[9], by[9];
        for (int i = 0; i < 9; i++) {
            float r = i == 0 ? 178 : 32 + (i * 29) % 61;
            float x = 960 + ((i * 719) % 1660 - 830) * (i != 0) + 120 * sinf(t * .19 + i * 3);
            float y = 415 + 125 * cosf(t * .23 + i * 5) + ((i * 109) % 390 - 195) * (i != 0);
            if (have_pip && i == 1) {
                float dx[] = {72*cosf(angle), 40*sinf(angle), 78*sinf(angle), 61*sinf(angle)};
                float dy[] = {84*sinf(angle), 110*cosf(angle), 26*cosf(2*angle), 95*sinf(2*angle)};
                child_x += .09f * (661 + dx[pip_move] - child_x);
                child_y += .09f * (413 + dy[pip_move] - child_y);
                x = child_x;
                y = child_y;
                r = 58;
            }
            if (have_pip && i == 0)
                x = 1010 + 76 * sinf(t * .19);
            bx[i] = x;
            by[i] = y - .28f * r;
            if (have_pip)
                tint = i == 0 ? 0 : (i == 1 ? pip_color + 1 : -1);
            bloom(x, y, r, have_pip && i == 1 ? angle * 1.9f : t + i * 8, .5 + .49 * sinf(i * 17 + t * .076), i ? 8 : 23);
            tint = -1;
        }
        // Each arrival selects the nearest bell still waiting in this round.
        static int from = -1, to, seen;
        static double departure;
        if (from < 0 || age - departure >= 1.6) {
            from = from < 0 ? (preview ? 0 : rand() % 9) : to;
            seen |= 1 << from;
            if (seen == 511)
                seen = 1 << from;
            float best = 1e9f;
            for (int j = 0; j < 9; j++)
                if (!(seen & (1 << j))) {
                    float dx = bx[j] - bx[from], dy = by[j] - by[from];
                    if (dx * dx + dy * dy < best) {
                        best = dx * dx + dy * dy;
                        to = j;
                    }
                }
            departure = age;
        }
        float elapsed = preview ? .95f : age - departure;
        // Pip's idea: the direct handoff between the two bells turns amber.
        if (have_pip && ((from == 0 && to == 1) || (from == 1 && to == 0)))
            tint = 3;
        for (int k = 0; k < 400; k++) {
            float u = elapsed / 1.35f - k * .0008f;
            if (u < 0 || u > 1)
                continue;
            float px = bx[from] + u * (bx[to] - bx[from]);
            float py = by[from] + u * (by[to] - by[from]) - 65 * sinf(3.141593f * u);
            for (int d = -5; d <= 5; d++)
                glow(px, py + d, (1 - k / 400.f) * .75f / (1 + d * d), .78f - .68f * (k / 400.f));
        }
        tint = -1;
        // The receiving bell gathers a halo into the arriving pulse.
        if (elapsed > .55f && elapsed < 1.35f) {
            float u = (elapsed - .55f) / .8f, r = 46 - 38 * u;
            float light = .48f * sinf(3.141593f * u);
            for (int k = 0; k < 240; k++) {
                float a = k * .02617994f;
                glow(bx[to] + r * cosf(a), by[to] + r * sinf(a), light, .15f);
            }
        }
        // Hold a warm ember at the receiver until the next departure.
        if (elapsed >= 1.35f) {
            float light = .85f * sinf((elapsed - 1.35f) * 12.56637f);
            for (int y = -16; y <= 16; y++)
                for (int x = -16; x <= 16; x++)
                    glow(bx[to] + x, by[to] + y, light * expf(-(x * x + y * y) / 64.f), .85f);
        }
        int shared = have_pip && ((from == 0 && to == 1) || (from == 1 && to == 0));
        if (shared)
            tint = 3;
        else if (have_pip && from < 2)
            tint = from ? pip_color + 1 : 0;
        float radius = 8 + elapsed * 54;
        // Ease the outgoing ripple away as the receiving halo gathers.
        float fade = fmaxf(0.f, (elapsed - .55f) / .8f);
        fade = fminf(1.f, fade);
        float ripple = .8f * expf(-2 * elapsed) * (1 - fade * fade * (3 - 2 * fade));
        for (int k = 0; k < 500; k++) {
            float a = k * .01256637f;
            glow(bx[from] + radius * cosf(a), by[from] + radius * sinf(a), ripple, .42f);
        }
        if (shared) {
            tint = 4;
            for (int k = 0; k < 500; k++) {
                float a = k * .01256637f;
                glow(bx[from] + (radius + 3) * cosf(a), by[from] + (radius + 3) * sinf(a),
                     ripple * .45f, 0);
            }
        }
        tint = -1;
        if (preview)
            return write_preview();
        radio_panel(time(NULL), age);
        char line[96];
        label(60, 44, 3, 0xafff, "T I D E G L A S S");
        label(62, 101, 2, 0x6454, "PULSE RELAY");
        snprintf(line, sizeof line, "THERMAL CURRENT  %.1f F", heat * 1.8 + 32);
        label(1370, 55, 2, 0xafff, line);
        const char *phase[] = { "EXPANDING THE BELLS", "DRAWING IN THE BELLS" };
        snprintf(line, sizeof line, "LIVE   /   %s   +   TRACING 62 WAVES",
                 phase[cosf(t * 1.7) < 0]);
        label(62, 946, 2, 0xff12, caption);
        label(62, 995, 2, 0xafff, line);
        snprintf(line, sizeof line, "DRIFT   %04ld:%02ld:%02ld", (long) age / 3600,
                 (long) age / 60 % 60, (long) age % 60);
        label(1430, 995, 2, 0xfcb1, line);
        if (have_pip) {
            label((int) bx[0] - 25, (int) by[0] - 132, 1, 0xfbf9, "CODEX");
            label((int) bx[1] - 15, (int) by[1] - 64, 1, 0xefff, "PIP");
            pip_panel();
        }
        if (pwrite(fd, frame, sizeof frame, 0) != sizeof frame) {
            perror("frame");
            return 3;
        }
        double delay = .066667 - (now() - a);
        if (delay > 0)
            usleep(delay * 1e6);
    }
}
