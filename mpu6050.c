#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <stdint.h>
#include <math.h>

#define MPU6050_ADDR   0x68
#define I2C_DEV        "/dev/i2c-2"

static int fd;

int mpu6050_init(void)
{
    fd = open(I2C_DEV, O_RDWR);
    if (fd < 0) { perror("open i2c-2"); return -1; }
    if (ioctl(fd, I2C_SLAVE, MPU6050_ADDR) < 0) {
        perror("ioctl I2C_SLAVE"); close(fd); return -1;
    }
    /* 唤醒设备，退出 sleep */
    uint8_t buf[2] = {0x6B, 0x00};
    if (write(fd, buf, 2) != 2) { perror("wake"); return -1; }
    /* 加速度计量程 ±2g */
    buf[0] = 0x1C; buf[1] = 0x00;
    write(fd, buf, 2);
    /* 可选：DLPF 配置 0x1A = 0x03 */
    buf[0] = 0x1A; buf[1] = 0x03;
    write(fd, buf, 2);
    return 0;
}

int mpu6050_read_accel(float *ax, float *ay, float *az)
{
    uint8_t reg = 0x3B;
    uint8_t data[6];
    if (write(fd, &reg, 1) != 1) return -1;
    if (read(fd, data, 6) != 6) return -1;

    int16_t raw_x = (int16_t)((data[0] << 8) | data[1]);
    int16_t raw_y = (int16_t)((data[2] << 8) | data[3]);
    int16_t raw_z = (int16_t)((data[4] << 8) | data[5]);

    /* ±2g 量程：16384 LSB/g */
    *ax = raw_x / 16384.0f;
    *ay = raw_y / 16384.0f;
    *az = raw_z / 16384.0f;
    return 0;
}