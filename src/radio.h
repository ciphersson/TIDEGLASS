#ifndef RADIO_DIR
#define RADIO_DIR "/run/tideglass-radio"
#endif
static float radio_target(long now)
{
    static long previous_stamp;
    static double previous_rms;
    static float glint;
    FILE *f = fopen(RADIO_DIR "/level", "r");
    long stamp;
    int change;
    double rms;
    int ok = f ? fscanf(f, "%ld %d %lf", &stamp, &change, &rms) : 0;
    if (f)
        fclose(f);
    // Validate the representation even under -ffast-math.
    uint64_t bits = 0;
    if (ok == 3)
        memcpy(&bits, &rms, sizeof bits);
    if (ok != 3 || stamp > now || stamp < now - 8 || change < -1000 || change > 1000 ||
        (bits >> 52) >= 2047 || rms <= 0 || rms > 256) {
        previous_stamp = 0;
        glint = 0;
        return 0;
    }
    glint *= .5f;
    if (previous_stamp && stamp > previous_stamp && stamp - previous_stamp <= 8) {
        double delta = fabs(rms - previous_rms) / previous_rms;
        glint = fmaxf(glint, fmin(.32, 10 * delta));
    }
    previous_stamp = stamp;
    previous_rms = rms;
    float level = .5f + .0005f * change;
    return level + (1 - level) * glint;
}

// A center-zero meter. The radio supplies basis points relative to recent RMS.
static void meter_rect(int x, int y, int w, int h, uint16_t ink)
{
    for (int j = y; j < y + h; j++)
        for (int i = x; i < x + w; i++)
            frame[j][i] = ink;
}

static void radio_panel(long sec, double elapsed)
{
    static double poll;
    static long stamp;
    static unsigned hz;
    static int bp;
    static float needle;
    if (elapsed >= poll) {
        poll = elapsed + .1;
        FILE *m = fopen(RADIO_DIR "/meter", "r");
        if (!m || fscanf(m, "%ld %u %d", &stamp, &hz, &bp) != 3)
            stamp = 0;
        if (m)
            fclose(m);
    }
    static int seen;
    if (stamp > 0)
        seen = 1;
    if (!seen)
        return;
    int live = stamp > 0 && stamp <= sec && stamp >= sec - 2 && hz >= 50000000 &&
        hz <= 2000000000 && bp >= -5000 && bp <= 5000;
    for (int y = 676; y < 792; y++)
        for (int x = 1402; x < 1866; x++) {
            unsigned v = frame[y][x];
            frame[y][x] = x < 1405 ? 0x56d9 : ((v >> 3) & 0x18e3) + 0x0063;
        }
    label(1424, 689, 1, 0x7d98, "RTL-SDR");
    char text[40];
    if (live)
        snprintf(text, sizeof text, "%u.%03u MHz", hz / 1000000, (hz / 1000) % 1000);
    else
        strcpy(text, "---.--- MHz");
    label(1554, 689, 1, 0xdfff, text);
    meter_rect(1766, 694, 6, 6, live ? 0x77d5 : 0xff12);
    label(1784, 689, 1, live ? 0x77d5 : 0xff12, live ? "LIVE" : "IDLE");
    if (!live)
        needle = 0;
    else
        needle += .42f * (fminf(1, fmaxf(-1, bp / 1500.f)) - needle);
    int end = 1634 + (int) (needle * 208);
    for (int i = 0; i < 60; i++) {
        int x = 1425 + 7 * i;
        int lit = live && (x < 1634 ? x + 2 >= end : x + 2 <= end);
        int ink =
            x < 1634 ? rgb(6, 42 + i / 2, 31) : rgb(12 + (i - 30) * 19 / 29, 59 - (i - 30) / 2,
                                                    24 - (i - 30) / 2);
        meter_rect(x, 722, 5, 12, lit ? ink : 0x1988);
    }
    meter_rect(1633, 717, 2, 22, 0xdfff);
    if (live)
        meter_rect(end - 1, 719, 3, 18, 0xffff);
    label(1424, 754, 1, 0x86df, "-15%");
    label(1794, 754, 1, 0xff12, "+15%");
    if (live)
        snprintf(text, sizeof text, "RMS CHANGE  %+.2f%%", bp * .01);
    else
        strcpy(text, "WAITING FOR SIGNAL");
    label(1634 - 5 * (int) strlen(text), 754, 1, 0xdfff, text);
}

static void wave_light(float light[10], float goal)
{
    static float signal_level, echo;
    // Catch rising radio energy quickly, letting dips open above the lingering echo.
    signal_level += (goal > signal_level ? .10f : .09f) * (goal - signal_level);
    // Let the lower radio lines follow the crest with a fading echo.
    echo += .04f * (signal_level - echo);

    // A falling crest opens a dark seam that closes as its echo catches up.
    float dip = fmaxf(0.f, echo - signal_level);
    for (int j = 0; j < 10; j++) {
        float u = j / 9.f, band = signal_level + (echo - signal_level) * u;
        light[j] = fmaxf(0.f, band - 4.f * u * (1.f - u) * dip) * (10 - j) * .019f;
    }
}
