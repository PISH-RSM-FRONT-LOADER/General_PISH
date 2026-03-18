// Security&ActuatorManagement[SAM]
// Драйвер управления клапанами забора/слива топлива

#ifndef SAM3_FUELVALVECONTROL_H
#define SAM3_FUELVALVECONTROL_H

// Коды состояния
#define SAM3_OK     0
#define SAM3_ERROR  1

// Состояния клапанов
#define VALVE_CLOSED  0
#define VALVE_OPEN    1

// Типы клапанов
#define VALVE_INTAKE  0  // Клапан забора топлива
#define VALVE_DRAIN   1  // Клапан слива топлива

// Прототипы функций
int SAM3_Init();
int SAM3_SetValve(int valveType, int state);
int SAM3_GetValve(int valveType);
int SAM3_OpenIntakeValve();
int SAM3_CloseIntakeValve();
int SAM3_OpenDrainValve();
int SAM3_CloseDrainValve();
int SAM3_GetFuelLevel(float* level);
int SAM3_CAN_Send(int id, char* data, int len);
int SAM3_CAN_Receive(int* id, char* data, int* len);

#endif
