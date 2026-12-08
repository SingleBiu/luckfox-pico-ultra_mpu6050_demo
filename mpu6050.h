#if !defined(__MPU6050_H__)
#define __MPU6050_H__

int mpu6050_init(void);
int mpu6050_read_accel(float *ax, float *ay, float *az);

#endif
