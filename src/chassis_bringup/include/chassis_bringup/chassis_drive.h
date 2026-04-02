#ifndef __CHASSIS_DRIVER_H_
#define __CHASSIS_DRIVER_H_

#include "ros/ros.h"
#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <cstring>
#include <serial/serial.h>
#include <tf/transform_broadcaster.h>
#include <std_msgs/Float32.h>
#include <nav_msgs/Odometry.h>
#include <sensor_msgs/Imu.h>
#include <geometry_msgs/Twist.h>

//通信协议常量
#define FRAME_HEADER 0x7B
#define FRAME_TAIL   0X7D
#define RECEIVE_DATA_SIZE 24
#define SEND_DATA_SIZE 11

//校验
#define SEND_DATA_CHECK 1
#define READ_DATA_CHECK 0

//IMU数据转换比率
#define GYROSCOPE_RATIO 0.00026644f
#define ACCEl_RATIO 1671.84f


//外部IMU数据变量说明
extern sensor_msgs::Imu Mpu6050;

// 里程计协方差矩阵 (用于robot_pose_ekf)
// Odometry covariance matrices (for robot_pose_ekf)
const double odom_pose_covariance[36]  = {1e-3,    0,    0,    0,    0,    0,
                                            0, 1e-3,    0,    0,    0,    0,
                                            0,    0,  1e6,    0,    0,    0,
                                            0,    0,    0,  1e6,    0,    0,
                                            0,    0,    0,    0,  1e6,    0,
                                            0,    0,    0,    0,    0,  1e3};
const double odom_pose_covariance2[36] = {1e-9,    0,    0,    0,    0,    0,
                                            0, 1e-3, 1e-9,    0,    0,    0,
                                            0,    0,  1e6,    0,    0,    0,
                                            0,    0,    0,  1e6,    0,    0,
                                            0,    0,    0,    0,  1e6,    0,
                                            0,    0,    0,    0,    0, 1e-9};
const double odom_twist_covariance[36] = {1e-3,    0,    0,    0,    0,    0,
                                            0, 1e-3,    0,    0,    0,    0,
                                            0,    0,  1e6,    0,    0,    0,
                                            0,    0,    0,  1e6,    0,    0,
                                            0,    0,    0,    0,  1e6,    0,
                                            0,    0,    0,    0,    0,  1e3};
const double odom_twist_covariance2[36]= {1e-9,    0,    0,    0,    0,    0,
                                            0, 1e-3, 1e-9,    0,    0,    0,
                                            0,    0,  1e6,    0,    0,    0,
                                            0,    0,    0,  1e6,    0,    0,
                                            0,    0,    0,    0,  1e6,    0,
                                            0,    0,    0,    0,    0, 1e-9};


//存储速度及位置
typedef struct __Vel_Pos_Data_
{
    float X;
    float Y;
    float Z;

}Vel_Pos_Data;

//存储下位机发送的原始IMU数据
typedef struct __MPU6050_DATA_
{
    short accele_x_data;
    short accele_y_data;
    short accele_z_data;
    short gyros_x_data;
    short gyros_y_data;
    short gyros_z_data;

}MPU6050_DATA;
//发送给下位机的数据结构体
typedef struct _SEND_DATA_
{
    uint8_t tx[SEND_DATA_SIZE];
}SEND_DATA;
//从下位机接收的数据帧结构体
typedef struct _RECEIVE_DATA_
{
    uint8_t rx[RECEIVE_DATA_SIZE];
}RECEIVE_DATA;



/**
 * @brief 机器人底盘控制类
 * @details 负责与下位机通信 解析传感器数据 计算并发布里程计、IMU、电压
 */
class turn_on_robot
{
    public:
        /**
         * @brief 构造函数 用于初始化
         */
        turn_on_robot();

        /**
         * @brief 解构函数
         */
        ~turn_on_robot();

        /**
         * @brief 主循环函数
         */
        void Control();

        //串口通信对象
        serial::Serial Stm32_Serial;

    private:
        //ROS相关句柄和变量
        ros::NodeHandle n;
        ros::Time _Now,_Last_Time;
        float Sampling_Time;

        //ROS订阅者和发布者
        ros::Subscriber Cmd_Vel_Sub;
        ros::Publisher odom_publisher, imu_publisher, voltage_publisher;

        //回调函数和话题发布函数
        void Cmd_Vel_Callback(const geometry_msgs::Twist &twist_aux);
        void Publish_Odom(); 
        void Publish_ImuSensor();
        void Publish_Voltage();

        //数据处理函数
        unsigned char Check_Sum(unsigned char Count_Number,unsigned char mode);
        bool Get_Sensor_Data();
        short Bytes_To_Short(uint8_t Data_Low,uint8_t Data_High);
        float Odom_Trans(uint8_t Data_Low, uint8_t Data_High);
        //参数和配置变量
        std::string usart_port_name, robot_frame_id, gyro_frame_id, odom_frame_id;
        int serial_baud_rate;
        float odom_x_scale,odom_y_scale,odom_z_scale_positive,odom_z_scale_negative;


        //数据存储结构体
        SEND_DATA Send_Data;
        RECEIVE_DATA Receive_Data;
        Vel_Pos_Data Robot_Pos;
        Vel_Pos_Data Robot_Vel;
        MPU6050_DATA Mpu6050_Data;
        float Power_voltage;
};
#endif