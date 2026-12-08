

#include <math.h>
#include "mpu6050.h"
#include "lcd.h"

#define PI 3.14159265f
#define BALL_R 18

int main(void)
{
    lcd_init();
    if (mpu6050_init() < 0) return -1;

    int cx0 = WIDTH / 2, cy0 = HEIGHT / 2;
    float ax, ay, az;
    float roll_f = 0, pitch_f = 0;

    while (1) {
        if (mpu6050_read_accel(&ax, &ay, &az) < 0) break;

        float roll  = atan2f(-ax, az) * 180.0f / PI;
        float pitch = atan2f(ay, sqrtf(ax*ax + az*az)) * 180.0f / PI;

        /* 简单低通滤波，让球运动更平滑 */
        roll_f  = roll_f  * 0.8f + roll  * 0.2f;
        pitch_f = pitch_f * 0.8f + pitch * 0.2f;

        /* 限幅 ±90°，映射到屏幕可用半径 */
        float max_ang = 90.0f;
        float max_off_x = WIDTH / 2  - BALL_R - 4;
        float max_off_y = HEIGHT / 2 - BALL_R - 4;

        float r_clamped = fmaxf(-max_ang, fminf(max_ang, roll_f));
        float p_clamped = fmaxf(-max_ang, fminf(max_ang, pitch_f));

        int cx = cx0 + (int)(r_clamped / max_ang * max_off_x);
        int cy = cy0 + (int)(p_clamped / max_ang * max_off_y);

        lcd_draw_rect(0, 0, WIDTH, HEIGHT, WHITE);   /* 清屏 */
        lcd_draw_circle(cx, cy, BALL_R, RED);        /* 画红球 */

        usleep(33 * 1000);  /* ~30fps */
    }
    return 0;
}