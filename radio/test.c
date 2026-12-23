// Exercise the renderer with temporary inputs only. No radio or screen required.
#include <assert.h>
#define RADIO_DIR "."
#define main scene_main
#include "../src/sea.c"
#undef main

static void put(const char *name, const char *value)
{
    FILE *f = fopen(name, "w");
    assert(f && fputs(value, f) >= 0 && fclose(f) == 0);
}

int main(void)
{
    char dir[] = "/tmp/tideglass-test-XXXXXX";
    assert(mkdtemp(dir) && chdir(dir) == 0);
    assert(radio_target(100) == 0);
    radio_panel(100, 1);
    assert(frame[695][1767] == 0);
    put("level", "100 0 3.5");
    assert(radio_target(100) == .5f);
    put("level", "101 0 3.7");
    assert(radio_target(101) > .5f);
    assert(radio_target(110) == 0);
    put("level", "100 0 nan");
    assert(radio_target(100) == 0);
    put("meter", "100 99500000 -1200");
    for (int i = 1; i <= 20; i++)
        radio_panel(100, i + 1);
    assert(frame[695][1767] == 0x77d5 && frame[720][1468] == 0xffff);
    put("meter", "101 99500000 1200");
    for (int i = 22; i <= 41; i++)
        radio_panel(101, i);
    assert(frame[720][1800] == 0xffff);
    radio_panel(104, 42);
    assert(frame[695][1767] == 0xff12);
    float wave[10];
    wave_light(wave, 1);
    assert(wave[0] > wave[9] && wave[9] > 0);
    for (int i = 0; i < 300; i++)
        wave_light(wave, 0);
    assert(wave[0] < .00001f && wave[9] < .00001f);
    unlink("meter");
    unlink("level");
    assert(chdir("/") == 0 && rmdir(dir) == 0);
    puts("Radio readback, dips, rises, stale input and fade passed.");
}
