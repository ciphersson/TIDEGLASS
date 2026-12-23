#include <linux/videodev2.h>
#include <sys/ioctl.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <errno.h>
int main(void)
{
    int fd = open("/dev/swradio0", O_RDWR);
    if (fd < 0)
        return 1;
    struct v4l2_capability cap = { 0 };
    struct v4l2_format fmt = {.type = V4L2_BUF_TYPE_SDR_CAPTURE };
    if (ioctl(fd, VIDIOC_QUERYCAP, &cap) || strcmp((char *) cap.driver, "rtl2832_sdr") ||
        ioctl(fd, VIDIOC_G_FMT, &fmt) || fmt.fmt.sdr.pixelformat != V4L2_SDR_FMT_CU8)
        return 2;
    struct v4l2_frequency freq = {.tuner = 1,.type = V4L2_TUNER_RF,.frequency = 99500000 };
    if (ioctl(fd, VIDIOC_S_FREQUENCY, &freq))
        return 3;
    unsigned char b[65536];
    // Read back the center actually selected by the driver.
    unsigned hz = ioctl(fd, VIDIOC_G_FREQUENCY, &freq) == 0 ? freq.frequency : 0;
    double avg = 0, reference = 0, pair = 0;
    for (;;) {
        double power = 0;
        for (int j = 0; j < 16; j++) {
            ssize_t n = read(fd, b, sizeof b);
            if (n < 2 || n % 2)
                return 4;
            double x = 0, y = 0, q = 0;
            for (ssize_t i = 0; i < n; i += 2) {
                int a = b[i], c = b[i + 1];
                x += a;
                y += c;
                q += a * a + c * c;
            }
            double block = fmax(0, q / n - 2 * (x * x + y * y) / (n * n));
            power += block;
            pair += block;
            if (j % 2) {
                double sample = sqrt(pair * .5);
                pair = 0;
                if (!reference || fabs(sample - reference) > reference * .5)
                    reference = sample;
                int bp = (int) lrint(10000 * (sample - reference) / fmax(reference, 1));
                reference += .025 * (sample - reference);
                FILE *m = fopen("/run/tideglass-radio/meter.tmp", "w");
                if (m) {
                    int written = fprintf(m, "%ld %u %d\n", time(NULL), hz, bp);
                    if (!fclose(m) && written > 0)
                        rename("/run/tideglass-radio/meter.tmp", "/run/tideglass-radio/meter");
                }
            }
        }
        double rms = sqrt(power / 16);
        if (!avg)
            avg = rms;
        double response = fmin(1, fmax(-1, (rms - avg) * 10 / fmax(1, avg)));
        avg += .06 * (rms - avg);
        FILE *f = fopen("/run/tideglass-radio/tmp", "w");
        if (!f)
            return 5;
        int ok = fprintf(f, "%ld %d %.3f\n", time(NULL), (int) (response * 1000), rms);
        if (fclose(f) || ok < 0 || rename("/run/tideglass-radio/tmp", "/run/tideglass-radio/level"))
            return 6;
    }
}
