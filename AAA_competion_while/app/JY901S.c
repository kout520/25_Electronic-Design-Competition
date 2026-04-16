
#include "headfile.h"
static I2C_HandleTypeDef *jy901s_hi2c;

// 初始化I2C接口
void JY901S_Init(I2C_HandleTypeDef *hi2c) {
    jy901s_hi2c = hi2c;
}

// 读取2字节数据并转换为有符号整数
static int16_t ReadReg16(uint8_t reg) {
    uint8_t buf[2];
    HAL_StatusTypeDef status;
    
    status = HAL_I2C_Mem_Read(jy901s_hi2c, JY901S_ADDR, reg, 
                             I2C_MEMADD_SIZE_8BIT, buf, 2, JY901S_TIMEOUT);
    
    if(status != HAL_OK) return 0;
    return (int16_t)((buf[1] << 8) | buf[0]);
}

// 获取加速度数据
HAL_StatusTypeDef JY901S_GetAcc(JY901S_Data *data) {
    int16_t raw;
    
    raw = ReadReg16(ACC_X_REG);
    data->acc[0] = (float)raw / 32768.0f * K_ACC;
    if(data->acc[0] >= K_ACC) data->acc[0] -= 2 * K_ACC;
    
    raw = ReadReg16(ACC_Y_REG);
    data->acc[1] = (float)raw / 32768.0f * K_ACC;
    if(data->acc[1] >= K_ACC) data->acc[1] -= 2 * K_ACC;
    
    raw = ReadReg16(ACC_Z_REG);
    data->acc[2] = (float)raw / 32768.0f * K_ACC;
    if(data->acc[2] >= K_ACC) data->acc[2] -= 2 * K_ACC;
    
    return HAL_OK;
}

// 获取陀螺仪数据
HAL_StatusTypeDef JY901S_GetGyro(JY901S_Data *data) {
    int16_t raw;
    
    raw = ReadReg16(GYRO_X_REG);
    data->gyro[0] = (float)raw / 32768.0f * K_GYRO;
    if(data->gyro[0] >= K_GYRO) data->gyro[0] -= 2 * K_GYRO;
    
    raw = ReadReg16(GYRO_Y_REG);
    data->gyro[1] = (float)raw / 32768.0f * K_GYRO;
    if(data->gyro[1] >= K_GYRO) data->gyro[1] -= 2 * K_GYRO;
    
    raw = ReadReg16(GYRO_Z_REG);
    data->gyro[2] = (float)raw / 32768.0f * K_GYRO;
    if(data->gyro[2] >= K_GYRO) data->gyro[2] -= 2 * K_GYRO;
    
    return HAL_OK;
}

// 获取角度数据
HAL_StatusTypeDef JY901S_GetAngle(JY901S_Data *data) {
   int16_t raw;
    
    raw = ReadReg16(ANGLE_X_REG);
    data->angle[0] = (float)raw / 32768.0f * K_ANGLE;
    if(data->angle[0] >= K_ANGLE) data->angle[0] -= 2 * K_ANGLE;
    
    raw = ReadReg16(ANGLE_Y_REG);
    data->angle[1] = (float)raw / 32768.0f * K_ANGLE;
    if(data->angle[1] >= K_ANGLE) data->angle[1] -= 2 * K_ANGLE;
    
    raw = ReadReg16(ANGLE_Z_REG);
    data->angle[2] = (float)raw / 32768.0f * K_ANGLE;
    if(data->angle[2] >= K_ANGLE) data->angle[2] -= 2 * K_ANGLE;
    
    return HAL_OK;
}
