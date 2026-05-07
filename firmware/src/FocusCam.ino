#include <AccelStepper.h>

// --- 电机与步数配置 ---
#define STEP_PIN 2
#define DIR_PIN 3
AccelStepper myStepper(AccelStepper::DRIVER, STEP_PIN, DIR_PIN);

// 步数转换比例：如果你是 TMC2209 默认 16 细分，就是 3200步/圈 = 8.889
const float STEPS_PER_DEGREE = 8.889; 

// --- UWB 配置 ---
#define UWB_RX_PIN 9
#define UWB_TX_PIN 6  // 之前确定的安全引脚
uint8_t buffer[50];
int buf_idx = 0;
bool is_sync = false;

// ==========================================
// 🎥 电影级调参区（去球场实测时，重点改这几个值）
// ==========================================
// 1. 速度与柔和度
const int MAX_SPEED = 800;       // 极速大幅降低：防止转头过快导致画面眩晕
const int ACCELERATION = 200;    // 加速度极速降低：解决“刹不住车”，数值越小启动/刹车越柔和

// 2. 惰性死区（容忍范围）
const int DEADZONE_DEGREE = 12;  // 12度以内的移动，云台装死不动！让目标在画面中央区域自由活动

// 3. 算法级防抖（低通滤波）
float smoothed_azimuth = 0;      // 存放平滑处理后的角度
const float FILTER_FACTOR = 0.08; // 滤波系数(0.01~1.0)：数值越小越丝滑，但跟随会有些许“滞后感”(拖尾感)，非常适合体育跟拍

// 全局变量
float last_target_azimuth = 0; 

void setup() {
  Serial.begin(115200);
  Serial1.begin(115200, SERIAL_8N1, UWB_RX_PIN, UWB_TX_PIN);

  // 注入电影级加减速参数
  myStepper.setMaxSpeed(MAX_SPEED);     
  myStepper.setAcceleration(ACCELERATION); 

  Serial.println("🎥 自动追踪云台 3.0 (体育跟拍沉稳版) 启动！");
  Serial.println("⚠️ 提示：开机时请将 UWB 正面与相机镜头对齐正前方！");
}

void loop() {
  // 1. 步进电机底层驱动（极速循环，必须在最外层）
  myStepper.run();

  // 2. 解析 UWB 数据流
  while (Serial1.available()) {
    uint8_t b = Serial1.read();
    
    // 寻找 0xFF FF FF FF 包头
    if (!is_sync) {
      buffer[buf_idx] = b;
      buf_idx++;
      if (buf_idx >= 4) {
        if (buffer[0] == 0xFF && buffer[1] == 0xFF && buffer[2] == 0xFF && buffer[3] == 0xFF) {
          is_sync = true;
        } else {
          buffer[0] = buffer[1]; buffer[1] = buffer[2]; buffer[2] = buffer[3];
          buf_idx = 3;
        }
      }
    } 
    // 提取包体数据
    else {
      buffer[buf_idx] = b;
      buf_idx++;
      
      // 等待 37 字节完整包
      if (buf_idx >= 37) {
        if (buffer[8] == 0x20 && buffer[9] == 0x01) { 
          
          // 提取当前瞬间的绝对方位角
          int16_t raw_current_azimuth = (int16_t)((buffer[24] << 8) | buffer[25]);
          
          // ==========================================
          // 🧠 核心算法 1：低通滤波处理
          // 不要相信瞬间的角度，而是跟历史轨迹进行“加权平均”
          // ==========================================
          smoothed_azimuth = (raw_current_azimuth * FILTER_FACTOR) + (smoothed_azimuth * (1.0 - FILTER_FACTOR));
          
          // ==========================================
          // 🧠 核心算法 2：宽阔死区判断
          // 只有当平滑后的角度与云台当前指向的差值，超出了我们的容忍范围，才下达移动指令
          // ==========================================
          if (abs(smoothed_azimuth - last_target_azimuth) >= DEADZONE_DEGREE) {
             
             // 更新目标位置
             last_target_azimuth = smoothed_azimuth;
             
             // 换算步数并下达平滑移动指令 (如果方向反了，把 last_target_azimuth 改成 -last_target_azimuth)
             long target_steps = last_target_azimuth * STEPS_PER_DEGREE;
             myStepper.moveTo(target_steps);
             
             // 调试输出
             Serial.print("🎯 目标出圈！原始角度:");
             Serial.print(raw_current_azimuth);
             Serial.print(" | 平滑角度:");
             Serial.print(smoothed_azimuth);
             Serial.print(" | 指令步数:");
             Serial.println(target_steps);
          }
        }
        // 重置状态机，迎接下一个数据包
        is_sync = false;
        buf_idx = 0;
      }
    }
  }
}