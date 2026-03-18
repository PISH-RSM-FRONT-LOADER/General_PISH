#include <iostream>
#include <queue>
#include <mutex>
#include <thread>
#include <atomic>
#include <functional>
#include <chrono>
#include <cmath>
#include <vector>

//=============================================================================
// 3.2 Класс управления дивертором ОРО (захват ковша)
//=============================================================================
class DivertorORO {
private:
    struct Task {
        enum class Action {
            GRAB,           // Захватить
            RELEASE,        // Отпустить
            TOGGLE,         // Переключить
            FORCE_GRAB,     // Принудительный захват
            EMERGENCY_RELEASE // Аварийное освобождение
        };
        
        Action action;
        int priority;
        std::function<void(bool)> callback;
        
        Task(Action act, int prio = 10, std::function<void(bool)> cb = nullptr)
            : action(act), priority(prio), callback(cb) {}
        
        bool operator>(const Task& other) const {
            return priority > other.priority;
        }
    };
    
    std::priority_queue<Task, std::vector<Task>, std::greater<Task>> taskQueue;
    std::mutex queueMutex;
    std::thread workerThread;
    std::atomic<bool> running;
    std::atomic<bool> grabbedState;
    std::atomic<bool> emergencyMode;
    
    bool hardwareGrab() {
        std::cout << "[ОРО] Захват ковша..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        return true;
    }
    
    bool hardwareRelease() {
        std::cout << "[ОРО] Освобождение ковша..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        return true;
    }
    
    bool hardwareForceGrab() {
        std::cout << "[ОРО] Принудительный захват!" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        return true;
    }
    
    bool hardwareEmergencyRelease() {
        std::cout << "[ОРО] АВАРИЙНОЕ ОСВОБОЖДЕНИЕ!" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        return true;
    }
    
    void processTask(const Task& task) {
        bool success = false;
        
        switch(task.action) {
            case Task::Action::GRAB:
                if(!emergencyMode) {
                    success = hardwareGrab();
                    if(success) grabbedState = true;
                }
                break;
                
            case Task::Action::RELEASE:
                if(!emergencyMode) {
                    success = hardwareRelease();
                    if(success) grabbedState = false;
                }
                break;
                
            case Task::Action::TOGGLE:
                if(!emergencyMode) {
                    if(grabbedState) {
                        success = hardwareRelease();
                        if(success) grabbedState = false;
                    } else {
                        success = hardwareGrab();
                        if(success) grabbedState = true;
                    }
                }
                break;
                
            case Task::Action::FORCE_GRAB:
                emergencyMode = true;
                success = hardwareForceGrab();
                if(success) grabbedState = true;
                break;
                
            case Task::Action::EMERGENCY_RELEASE:
                emergencyMode = true;
                success = hardwareEmergencyRelease();
                if(success) grabbedState = false;
                break;
        }
        
        if(task.callback) {
            task.callback(success);
        }
    }
    
    void workerFunction() {
        while(running) {
            Task currentTask(Task::Action::GRAB, 100);
            
            {
                std::lock_guard<std::mutex> lock(queueMutex);
                if(!taskQueue.empty()) {
                    currentTask = taskQueue.top();
                    taskQueue.pop();
                }
            }
            
            if(currentTask.priority != 100) {
                processTask(currentTask);
            }
            
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
    
public:
    DivertorORO() : running(true), grabbedState(false), emergencyMode(false) {
        workerThread = std::thread(&DivertorORO::workerFunction, this);
    }
    
    ~DivertorORO() {
        running = false;
        if(workerThread.joinable()) {
            workerThread.join();
        }
    }
    
    void grab(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(Task::Action::GRAB, priority, callback);
    }
    
    void release(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(Task::Action::RELEASE, priority, callback);
    }
    
    void toggle(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(Task::Action::TOGGLE, priority, callback);
    }
    
    void forceGrab(int priority = 5, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(Task::Action::FORCE_GRAB, priority, callback);
    }
    
    void emergencyRelease(int priority = 1, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(Task::Action::EMERGENCY_RELEASE, priority, callback);
    }
    
    bool isGrabbed() const { return grabbedState; }
    bool isEmergencyMode() const { return emergencyMode; }
    void resetEmergencyMode() { emergencyMode = false; }
};

//=============================================================================
// 3.3 Класс управления клапаном переднего ВОМ
//=============================================================================
class PTOValve {
private:
    struct Task {
        enum class Action {
            ENABLE,         // Включить
            DISABLE,        // Выключить
            TOGGLE,         // Переключить
            SET_SPEED,      // Установить скорость
            EMERGENCY_STOP  // Аварийная остановка
        };
        
        Action action;
        int speed;
        int priority;
        std::function<void(bool)> callback;
        
        Task(Action act, int prio = 10, int spd = 0, std::function<void(bool)> cb = nullptr)
            : action(act), speed(spd), priority(prio), callback(cb) {}
        
        bool operator>(const Task& other) const {
            return priority > other.priority;
        }
    };
    
    std::priority_queue<Task, std::vector<Task>, std::greater<Task>> taskQueue;
    std::mutex queueMutex;
    std::thread workerThread;
    std::atomic<bool> running;
    std::atomic<bool> enabled;
    std::atomic<int> currentSpeed;
    std::atomic<bool> emergencyStop;
    
    bool hardwareEnable() {
        std::cout << "[ВОМ] Включение переднего ВОМ..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        return true;
    }
    
    bool hardwareDisable() {
        std::cout << "[ВОМ] Выключение переднего ВОМ..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        return true;
    }
    
    bool hardwareSetSpeed(int speed) {
        std::cout << "[ВОМ] Установка скорости: " << speed << " об/мин" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        return true;
    }
    
    bool hardwareEmergencyStop() {
        std::cout << "[ВОМ] АВАРИЙНАЯ ОСТАНОВКА!" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        return true;
    }
    
    void processTask(const Task& task) {
        bool success = false;
        
        switch(task.action) {
            case Task::Action::ENABLE:
                if(!emergencyStop) {
                    success = hardwareEnable();
                    if(success) enabled = true;
                }
                break;
                
            case Task::Action::DISABLE:
                if(!emergencyStop) {
                    success = hardwareDisable();
                    if(success) enabled = false;
                }
                break;
                
            case Task::Action::TOGGLE:
                if(!emergencyStop) {
                    if(enabled) {
                        success = hardwareDisable();
                        if(success) enabled = false;
                    } else {
                        success = hardwareEnable();
                        if(success) enabled = true;
                    }
                }
                break;
                
            case Task::Action::SET_SPEED:
                if(!emergencyStop && enabled) {
                    success = hardwareSetSpeed(task.speed);
                    if(success) currentSpeed = task.speed;
                }
                break;
                
            case Task::Action::EMERGENCY_STOP:
                emergencyStop = true;
                success = hardwareEmergencyStop();
                enabled = false;
                currentSpeed = 0;
                break;
        }
        
        if(task.callback) {
            task.callback(success);
        }
    }
    
    void workerFunction() {
        while(running) {
            Task currentTask(Task::Action::DISABLE, 100);
            
            {
                std::lock_guard<std::mutex> lock(queueMutex);
                if(!taskQueue.empty()) {
                    currentTask = taskQueue.top();
                    taskQueue.pop();
                }
            }
            
            if(currentTask.priority != 100) {
                processTask(currentTask);
            }
            
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
    
public:
    PTOValve() : running(true), enabled(false), currentSpeed(0), emergencyStop(false) {
        workerThread = std::thread(&PTOValve::workerFunction, this);
    }
    
    ~PTOValve() {
        running = false;
        if(workerThread.joinable()) {
            workerThread.join();
        }
    }
    
    void enable(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(Task::Action::ENABLE, priority, 0, callback);
    }
    
    void disable(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(Task::Action::DISABLE, priority, 0, callback);
    }
    
    void toggle(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(Task::Action::TOGGLE, priority, 0, callback);
    }
    
    void setSpeed(int speed, int priority = 5, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(Task::Action::SET_SPEED, priority, speed, callback);
    }
    
    void emergencyStop(int priority = 1, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(Task::Action::EMERGENCY_STOP, priority, 0, callback);
    }
    
    bool isEnabled() const { return enabled; }
    int getCurrentSpeed() const { return currentSpeed; }
    bool isEmergencyStop() const { return emergencyStop; }
    void resetEmergencyStop() { emergencyStop = false; }
};

//=============================================================================
// 3.4 Класс обработки кнопок: опускание/подъём ПНУ, выключение переднего ВОМ
//=============================================================================
class PNUButtonHandler {
private:
    struct ButtonTask {
        enum class ButtonType {
            LOWER,          // Опускание ПНУ
            RAISE,          // Подъем ПНУ
            PTO_OFF         // Выключение переднего ВОМ
        };
        
        ButtonType button;
        int priority;
        std::function<void(bool)> callback;
        
        ButtonTask(ButtonType btn, int prio = 10, std::function<void(bool)> cb = nullptr)
            : button(btn), priority(prio), callback(cb) {}
        
        bool operator>(const ButtonTask& other) const {
            return priority > other.priority;
        }
    };
    
    std::priority_queue<ButtonTask, std::vector<ButtonTask>, std::greater<ButtonTask>> taskQueue;
    std::mutex queueMutex;
    std::thread workerThread;
    std::atomic<bool> running;
    
    std::atomic<bool> isLowered;
    std::atomic<int> currentHeight;
    std::atomic<bool> ptoEnabled;
    
    bool hardwareLowerPNU() {
        std::cout << "[КНОПКИ] Опускание ПНУ..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        currentHeight = 0;
        isLowered = true;
        return true;
    }
    
    bool hardwareRaisePNU() {
        std::cout << "[КНОПКИ] Подъем ПНУ..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        currentHeight = 100;
        isLowered = false;
        return true;
    }
    
    bool hardwarePTOOff() {
        std::cout << "[КНОПКИ] Выключение переднего ВОМ..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        ptoEnabled = false;
        return true;
    }
    
    void processButton(const ButtonTask& task) {
        bool success = false;
        
        switch(task.button) {
            case ButtonTask::ButtonType::LOWER:
                success = hardwareLowerPNU();
                break;
                
            case ButtonTask::ButtonType::RAISE:
                success = hardwareRaisePNU();
                break;
                
            case ButtonTask::ButtonType::PTO_OFF:
                success = hardwarePTOOff();
                break;
        }
        
        if(task.callback) {
            task.callback(success);
        }
    }
    
    void workerFunction() {
        while(running) {
            ButtonTask currentTask(ButtonTask::ButtonType::LOWER, 100);
            
            {
                std::lock_guard<std::mutex> lock(queueMutex);
                if(!taskQueue.empty()) {
                    currentTask = taskQueue.top();
                    taskQueue.pop();
                }
            }
            
            if(currentTask.priority != 100) {
                processButton(currentTask);
            }
            
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
    
public:
    PNUButtonHandler() : running(true), isLowered(false), currentHeight(100), ptoEnabled(false) {
        workerThread = std::thread(&PNUButtonHandler::workerFunction, this);
    }
    
    ~PNUButtonHandler() {
        running = false;
        if(workerThread.joinable()) {
            workerThread.join();
        }
    }
    
    void pressLower(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(ButtonTask::ButtonType::LOWER, priority, callback);
    }
    
    void pressRaise(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(ButtonTask::ButtonType::RAISE, priority, callback);
    }
    
    void pressPTOOff(int priority = 8, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(ButtonTask::ButtonType::PTO_OFF, priority, callback);
    }
    
    void longPressLower(int duration_ms, int priority = 7, std::function<void(bool)> callback = nullptr) {
        std::cout << "[КНОПКИ] Длительное нажатие (опускание) " << duration_ms << "ms" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(duration_ms));
        pressLower(priority, callback);
    }
    
    void longPressRaise(int duration_ms, int priority = 7, std::function<void(bool)> callback = nullptr) {
        std::cout << "[КНОПКИ] Длительное нажатие (подъем) " << duration_ms << "ms" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(duration_ms));
        pressRaise(priority, callback);
    }
    
    bool isPNULowered() const { return isLowered; }
    int getPNUHeight() const { return currentHeight; }
    bool isPTOEnabled() const { return ptoEnabled; }
};

//=============================================================================
// 3.5 Класс автоматического позиционирования ПНУ
//=============================================================================
class PNUAutoPosition {
private:
    struct PositionTask {
        enum class PositionType {
            TRANSPORT,      // Транспортное положение
            WORK,           // Рабочее положение
            STORAGE,        // Хранение
            CUSTOM,         // Пользовательская позиция
            CALIBRATE       // Калибровка
        };
        
        PositionType type;
        int customHeight;
        int priority;
        std::function<void(bool)> callback;
        
        PositionTask(PositionType t, int prio = 10, int height = 0, std::function<void(bool)> cb = nullptr)
            : type(t), customHeight(height), priority(prio), callback(cb) {}
        
        bool operator>(const PositionTask& other) const {
            return priority > other.priority;
        }
    };
    
    std::priority_queue<PositionTask, std::vector<PositionTask>, std::greater<PositionTask>> taskQueue;
    std::mutex queueMutex;
    std::thread workerThread;
    std::atomic<bool> running;
    std::atomic<bool> isMoving;
    std::atomic<int> currentHeight;
    std::atomic<int> targetHeight;
    
    const int TRANSPORT_HEIGHT = 100;
    const int WORK_HEIGHT = 50;
    const int STORAGE_HEIGHT = 0;
    
    bool hardwareMoveToHeight(int height) {
        std::cout << "[АВТОПОЗИЦИЯ] Перемещение ПНУ на высоту: " << height << std::endl;
        smoothMove(currentHeight, height);
        currentHeight = height;
        return true;
    }
    
    bool hardwareCalibrate() {
        std::cout << "[АВТОПОЗИЦИЯ] Калибровка ПНУ..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(2000));
        currentHeight = 100;
        return true;
    }
    
    void smoothMove(int from, int to) {
        isMoving = true;
        int steps = std::abs(to - from);
        int direction = (to > from) ? 1 : -1;
        
        for(int i = 0; i <= steps; i++) {
            int intermediate = from + (i * direction);
            std::cout << "[АВТОПОЗИЦИЯ] Позиция: " << intermediate << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        
        isMoving = false;
        std::cout << "[АВТОПОЗИЦИЯ] Достигнута целевая позиция: " << to << std::endl;
    }
    
    void processPositionTask(const PositionTask& task) {
        bool success = false;
        
        switch(task.type) {
            case PositionTask::PositionType::TRANSPORT:
                targetHeight = TRANSPORT_HEIGHT;
                success = hardwareMoveToHeight(TRANSPORT_HEIGHT);
                break;
                
            case PositionTask::PositionType::WORK:
                targetHeight = WORK_HEIGHT;
                success = hardwareMoveToHeight(WORK_HEIGHT);
                break;
                
            case PositionTask::PositionType::STORAGE:
                targetHeight = STORAGE_HEIGHT;
                success = hardwareMoveToHeight(STORAGE_HEIGHT);
                break;
                
            case PositionTask::PositionType::CUSTOM:
                if(task.customHeight >= 0 && task.customHeight <= 100) {
                    targetHeight = task.customHeight;
                    success = hardwareMoveToHeight(task.customHeight);
                }
                break;
                
            case PositionTask::PositionType::CALIBRATE:
                success = hardwareCalibrate();
                targetHeight = currentHeight;
                break;
        }
        
        if(task.callback) {
            task.callback(success);
        }
    }
    
    void workerFunction() {
        while(running) {
            PositionTask currentTask(PositionTask::PositionType::TRANSPORT, 100);
            
            {
                std::lock_guard<std::mutex> lock(queueMutex);
                if(!taskQueue.empty()) {
                    currentTask = taskQueue.top();
                    taskQueue.pop();
                }
            }
            
            if(currentTask.priority != 100) {
                processPositionTask(currentTask);
            }
            
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
    
public:
    PNUAutoPosition() : running(true), isMoving(false), currentHeight(100), targetHeight(100) {
        workerThread = std::thread(&PNUAutoPosition::workerFunction, this);
    }
    
    ~PNUAutoPosition() {
        running = false;
        if(workerThread.joinable()) {
            workerThread.join();
        }
    }
    
    void moveToTransport(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(PositionTask::PositionType::TRANSPORT, priority, 0, callback);
    }
    
    void moveToWork(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(PositionTask::PositionType::WORK, priority, 0, callback);
    }
    
    void moveToStorage(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(PositionTask::PositionType::STORAGE, priority, 0, callback);
    }
    
    void moveToCustom(int height, int priority = 8, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(PositionTask::PositionType::CUSTOM, priority, height, callback);
    }
    
    void calibrate(int priority = 5, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(PositionTask::PositionType::CALIBRATE, priority, 0, callback);
    }
    
    bool isPNUMoving() const { return isMoving; }
    int getCurrentHeight() const { return currentHeight; }
    int getTargetHeight() const { return targetHeight; }
};

//=============================================================================
// 3.6 Класс плавающего режима ПНУ
//=============================================================================
class PNUFloatMode {
private:
    struct FloatTask {
        enum class Action {
            ENABLE,         // Включить плавающий режим
            DISABLE,        // Выключить плавающий режим
            TOGGLE,         // Переключить
            SET_SENSITIVITY, // Установить чувствительность
            AUTO_ADJUST     // Автоматическая подстройка
        };
        
        Action action;
        int sensitivity;
        int priority;
        std::function<void(bool)> callback;
        
        FloatTask(Action act, int prio = 10, int sens = 5, std::function<void(bool)> cb = nullptr)
            : action(act), sensitivity(sens), priority(prio), callback(cb) {}
        
        bool operator>(const FloatTask& other) const {
            return priority > other.priority;
        }
    };
    
    std::priority_queue<FloatTask, std::vector<FloatTask>, std::greater<FloatTask>> taskQueue;
    std::mutex queueMutex;
    std::thread workerThread;
    std::atomic<bool> running;
    std::atomic<bool> floatModeEnabled;
    std::atomic<int> currentSensitivity;
    std::atomic<bool> autoAdjustActive;
    
    bool hardwareEnableFloat() {
        std::cout << "[ПЛАВАЮЩИЙ РЕЖИМ] Включение плавающего режима ПНУ" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        return true;
    }
    
    bool hardwareDisableFloat() {
        std::cout << "[ПЛАВАЮЩИЙ РЕЖИМ] Выключение плавающего режима ПНУ" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        return true;
    }
    
    bool hardwareSetSensitivity(int level) {
        if(level < 1 || level > 10) return false;
        
        std::cout << "[ПЛАВАЮЩИЙ РЕЖИМ] Установка чувствительности: " << level << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        return true;
    }
    
    bool hardwareAutoAdjust() {
        std::cout << "[ПЛАВАЮЩИЙ РЕЖИМ] Автоматическая подстройка параметров..." << std::endl;
        
        for(int i = 0; i < 5; i++) {
            std::cout << "[ПЛАВАЮЩИЙ РЕЖИМ] Анализ условий " << i+1 << "/5" << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
        
        int optimalSensitivity = 7;
        currentSensitivity = optimalSensitivity;
        
        std::cout << "[ПЛАВАЮЩИЙ РЕЖИМ] Подобрана чувствительность: " << optimalSensitivity << std::endl;
        return true;
    }
    
    void floatModeSimulation() {
        if(floatModeEnabled) {
            static int counter = 0;
            counter++;
            
            if(counter % 50 == 0) {
                std::cout << "[ПЛАВАЮЩИЙ РЕЖИМ] Активен, чувствительность: " 
                          << currentSensitivity << std::endl;
            }
        }
    }
    
    void processFloatTask(const FloatTask& task) {
        bool success = false;
        
        switch(task.action) {
            case FloatTask::Action::ENABLE:
                success = hardwareEnableFloat();
                if(success) floatModeEnabled = true;
                break;
                
            case FloatTask::Action::DISABLE:
                success = hardwareDisableFloat();
                if(success) floatModeEnabled = false;
                autoAdjustActive = false;
                break;
                
            case FloatTask::Action::TOGGLE:
                if(floatModeEnabled) {
                    success = hardwareDisableFloat();
                    if(success) {
                        floatModeEnabled = false;
                        autoAdjustActive = false;
                    }
                } else {
                    success = hardwareEnableFloat();
                    if(success) floatModeEnabled = true;
                }
                break;
                
            case FloatTask::Action::SET_SENSITIVITY:
                if(floatModeEnabled) {
                    success = hardwareSetSensitivity(task.sensitivity);
                    if(success) currentSensitivity = task.sensitivity;
                }
                break;
                
            case FloatTask::Action::AUTO_ADJUST:
                if(floatModeEnabled) {
                    autoAdjustActive = true;
                    success = hardwareAutoAdjust();
                    autoAdjustActive = false;
                }
                break;
        }
        
        if(task.callback) {
            task.callback(success);
        }
    }
    
    void workerFunction() {
        while(running) {
            FloatTask currentTask(FloatTask::Action::DISABLE, 100);
            
            {
                std::lock_guard<std::mutex> lock(queueMutex);
                if(!taskQueue.empty()) {
                    currentTask = taskQueue.top();
                    taskQueue.pop();
                }
            }
            
            if(currentTask.priority != 100) {
                processFloatTask(currentTask);
            }
            
            floatModeSimulation();
            
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
    
public:
    PNUFloatMode() : running(true), floatModeEnabled(false), currentSensitivity(5), autoAdjustActive(false) {
        workerThread = std::thread(&PNUFloatMode::workerFunction, this);
    }
    
    ~PNUFloatMode() {
        running = false;
        if(workerThread.joinable()) {
            workerThread.join();
        }
    }
    
    void enableFloat(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(FloatTask::Action::ENABLE, priority, 0, callback);
    }
    
    void disableFloat(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(FloatTask::Action::DISABLE, priority, 0, callback);
    }
    
    void toggleFloat(int priority = 10, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(FloatTask::Action::TOGGLE, priority, 0, callback);
    }
    
    void setSensitivity(int level, int priority = 8, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(FloatTask::Action::SET_SENSITIVITY, priority, level, callback);
    }
    
    void autoAdjust(int priority = 5, std::function<void(bool)> callback = nullptr) {
        std::lock_guard<std::mutex> lock(queueMutex);
        taskQueue.emplace(FloatTask::Action::AUTO_ADJUST, priority, 0, callback);
    }
    
    bool isFloatModeEnabled() const { return floatModeEnabled; }
    int getCurrentSensitivity() const { return currentSensitivity; }
    bool isAutoAdjustActive() const { return autoAdjustActive; }
};

//=============================================================================
// Главная функция для тестирования
//=============================================================================
int main() {
    std::cout << "=== СИСТЕМА УПРАВЛЕНИЯ ТРАКТОРОМ ===\n" << std::endl;
    
    DivertorORO divertorORO;
    PTOValve ptoValve;
    PNUButtonHandler pnuButtons;
    PNUAutoPosition pnuAutoPos;
    PNUFloatMode pnuFloat;
    
    // Тест дивертора ОРО
    std::cout << "\n--- Тест дивертора ОРО (захват ковша) ---" << std::endl;
    divertorORO.grab(10, [](bool success) {
        std::cout << "Захват ковша: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    divertorORO.release(8, [](bool success) {
        std::cout << "Освобождение ковша: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    // Тест ВОМ
    std::cout << "\n--- Тест переднего ВОМ ---" << std::endl;
    ptoValve.enable(10, [](bool success) {
        std::cout << "ВОМ включен: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    ptoValve.setSpeed(540, 8, [](bool success) {
        std::cout << "Скорость ВОМ 540 об/мин: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    // Тест кнопок ПНУ
    std::cout << "\n--- Тест кнопок ПНУ ---" << std::endl;
    pnuButtons.pressLower(10, [](bool success) {
        std::cout << "Опускание ПНУ: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    pnuButtons.longPressRaise(1000, 7, [](bool success) {
        std::cout << "Длительный подъем ПНУ: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    pnuButtons.pressPTOOff(5, [](bool success) {
        std::cout << "Выключение ВОМ кнопкой: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    // Тест автоматического позиционирования
    std::cout << "\n--- Тест автопозиционирования ПНУ ---" << std::endl;
    pnuAutoPos.moveToWork(10, [](bool success) {
        std::cout << "Перемещение в рабочее положение: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    pnuAutoPos.moveToCustom(75, 8, [](bool success) {
        std::cout << "Перемещение на высоту 75: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    pnuAutoPos.calibrate(5, [](bool success) {
        std::cout << "Калибровка: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    // Тест плавающего режима
    std::cout << "\n--- Тест плавающего режима ПНУ ---" << std::endl;
    pnuFloat.enableFloat(10, [](bool success) {
        std::cout << "Плавающий режим включен: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    pnuFloat.setSensitivity(8, 8, [](bool success) {
        std::cout << "Чувствительность 8: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    pnuFloat.autoAdjust(5, [](bool success) {
        std::cout << "Автоподстройка: " << (success ? "УСПЕХ" : "ОШИБКА") << std::endl;
    });
    
    // Даем время на выполнение всех задач
    std::this_thread::sleep_for(std::chrono::seconds(8));
    
    // Вывод финальных состояний
    std::cout << "\n=== ФИНАЛЬНЫЕ СОСТОЯНИЯ ===" << std::endl;
    std::cout << "Дивертор ОРО: " << (divertorORO.isGrabbed() ? "захвачен" : "свободен") << std::endl;
    std::cout << "ВОМ: " << (ptoValve.isEnabled() ? "включен" : "выключен") 
              << ", скорость: " << ptoValve.getCurrentSpeed() << " об/мин" << std::endl;
    std::cout << "ПНУ: " << (pnuButtons.isPNULowered() ? "опущено" : "поднято") 
              << ", высота: " << pnuAutoPos.getCurrentHeight() << std::endl;
    std::cout << "Плавающий режим: " << (pnuFloat.isFloatModeEnabled() ? "включен" : "выключен")
              << ", чувствительность: " << pnuFloat.getCurrentSensitivity() << std::endl;
    
    std::cout << "\n=== ТЕСТИРОВАНИЕ ЗАВЕРШЕНО ===" << std::endl;
    
    return 0;
}