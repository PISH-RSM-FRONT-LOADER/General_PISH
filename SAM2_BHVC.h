// Security&ActuatorManagement[SAM]
// SAM2_BrakeHydraValveControl
// Драйвер управления гидравлическим клапаном стояночного тормоза прицепа

#ifndef SAM2_BHVC_H
#define SAM2_BHVC_H

// Коды состояния
#define SAM2_OK     0
#define SAM2_ERROR  1

// Состояния клапана
#define VALVE_RELEASED  0  // Тормоз отпущен
#define VALVE_ENGAGED   1  // Тормоз затянут

// Команды управления
#define CMD_RELEASE     0  // Отпустить тормоз
#define CMD_ENGAGE      1  // Затянуть тормоз

// Прототипы функций
int SAM2_Init();
int SAM2_SetValve(int cmd);
int SAM2_GetValveState();
int SAM2_GetPressure(float* pressure);
int SAM2_CheckTrailerConnected(int* connected);
int SAM2_ProcessCANCommand();
int SAM2_CAN_Send(int id, char* data, int len);
int SAM2_CAN_Receive(int* id, char* data, int* len);

#endif
