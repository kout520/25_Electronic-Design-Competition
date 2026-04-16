#ifndef __JY901S_HAL_H
#define __JY901S_HAL_H


#define JY901S_ADDR        0x50 << 1  // I2C地址(7位地址需左移1位)
#define JY901S_TIMEOUT     100        // I2C超时(ms)

// 寄存器地址
#define ACC_X_REG          0x34
#define ACC_Y_REG          0x35
#define ACC_Z_REG          0x36
#define GYRO_X_REG         0x37
#define GYRO_Y_REG         0x38
#define GYRO_Z_REG         0x39
#define ANGLE_X_REG        0x3D
#define ANGLE_Y_REG        0x3E
#define ANGLE_Z_REG        0x3F

// 比例系数
#define K_ACC              (16.0f * 9.8f)
#define K_GYRO             2000.0f
#define K_ANGLE            180.0f

typedef struct {
    float acc[3];     // X/Y/Z加速度 (m/s2)
    float gyro[3];    // X/Y/Z角速度 (°/s)
    float angle[3];   // X/Y/Z角度 (°)
} JY901S_Data;

// 函数声明
void JY901S_Init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef JY901S_GetAcc(JY901S_Data *data);
HAL_StatusTypeDef JY901S_GetGyro(JY901S_Data *data);
HAL_StatusTypeDef JY901S_GetAngle(JY901S_Data *data);

#endif
