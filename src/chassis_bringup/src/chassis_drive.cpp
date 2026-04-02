#include "chassis_drive.h"
#include "Quaternion_Solution.h"


sensor_msgs::Imu Mpu6050;


/**
 * @brief 主函数
 * @details ROS初始化,创建Robot_Control函数进入主循环
 * @param argc 参数个数
 * @param argv 参数数组
 * @return int 退出状态码
 */
int main(int argc,char** argv)
{
    //ROS初始化，并设置节点名为“chassis_drive”
    ros::init(argc,argv,"chassis_drive");

    //实例化
    turn_on_robot Robot_Control;

    //进入主控循环
    Robot_Control.Control();

    return 0;
}


/**
 * @brief 将两个字节（小端模式）合并为一个short
 */
short turn_on_robot::Bytes_To_Short(uint8_t Data_Low,uint8_t Data_High)
{
    short transition_16;
    transition_16 = (Data_High << 8) | Data_Low;
    return transition_16;
}


/**
 * @brief 将来自下位机的里程计数据（两个字节）转换为m/s单位的浮点数。
 * @details 原始数据单位为mm/s。
 * @param Data_Low 低八位数据
 * @param Data_High 高八位数据
 * @return float 转换后的速度，单位m/s
 */
float turn_on_robot::Odom_Trans(uint8_t Data_Low, uint8_t Data_High)
{
    // Combine two bytes to a short, then convert from mm/s to m/s
    // 将两个字节合并为一个short，然后从 mm/s 转换为 m/s
    return Bytes_To_Short(Data_Low, Data_High) / 1000.0f;
}



/**
 * @brief 速度指令话题回调函数
 * @details 接受/cmd_val话题的速度质量，打包发送下位机
 */
void turn_on_robot::Cmd_Vel_Callback(const geometry_msgs::Twist &twist_aux)
{
    //准备要发送的数据帧
    Send_Data.tx[0] = FRAME_HEADER;
    Send_Data.tx[1] = 0;
    Send_Data.tx[2] = 0;

    //将速度从m转到mm并打包成小端序
    short linear_x_mm = static_cast<short>(twist_aux.linear.x*1000);
    Send_Data.tx[3] = linear_x_mm & 0xFF;
    Send_Data.tx[4] = (linear_x_mm >> 8) & 0xFF;

    short linear_y_mm = static_cast<short>(twist_aux.linear.y*1000);
    Send_Data.tx[5] = linear_y_mm & 0xFF;
    Send_Data.tx[6] = (linear_y_mm >> 8) & 0xFF;

    short linear_z_mm = static_cast<short>(twist_aux.linear.z*1000);
    Send_Data.tx[7] = linear_z_mm & 0xFF;
    Send_Data.tx[8] = (linear_z_mm >> 8) & 0xFF;

    //计算校验和并设置帧尾
    Send_Data.tx[9] = Check_Sum(9,SEND_DATA_CHECK);
    Send_Data.tx[10] = FRAME_TAIL;

    try
    {
        /* code */
        Stm32_Serial.write(Send_Data.tx,sizeof(Send_Data.tx));
    }
    catch(serial::IOException& e)
    {
        ROS_ERROR_STREAM("Unable to send data through serial port" << e.what());
    }


}
/**
 * @brief 发布IMU传感器数据
 * @details 将从下位机获取的IMU数据填充到sensor_msgs::Imu中并发布
 */
void turn_on_robot::Publish_ImuSensor()
{

    sensor_msgs::Imu Imu_Data_Pub;
    Imu_Data_Pub.header.stamp = ros::Time::now();
    Imu_Data_Pub.header.frame_id = gyro_frame_id;

    //填充姿态数据
    Imu_Data_Pub.orientation = Mpu6050.orientation;
    Imu_Data_Pub.orientation_covariance[0] = 1e6;
    Imu_Data_Pub.orientation_covariance[4] = 1e6;
    Imu_Data_Pub.orientation_covariance[8] = 1e-6;
   
   //填充角速度信息
    Imu_Data_Pub.angular_velocity = Mpu6050.angular_velocity;
    Imu_Data_Pub.angular_velocity_covariance[0] = 1e6; 
    Imu_Data_Pub.angular_velocity_covariance[4] = 1e6;
    Imu_Data_Pub.angular_velocity_covariance[6] = 1e-6;

    //填充线性加速度数据
    Imu_Data_Pub.linear_acceleration = Mpu6050.linear_acceleration;
    imu_publisher.publish(Imu_Data_Pub);
}





/**
 * @brief 发布里程计数据
 * @details 结合位置 姿态和数据信息 发布nav_msgs::Odometry信息 
 */
void turn_on_robot::Publish_Odom()
{
    geometry_msgs::Quaternion odom_quat = tf::createQuaternionMsgFromYaw(Robot_Pos.Z);

    nav_msgs::Odometry odom;
    odom.header.stamp = ros::Time::now();
    odom.header.frame_id = robot_frame_id;

    //设置位置
    odom.pose.pose.position.x = Robot_Pos.X;
    odom.pose.pose.position.y = Robot_Pos.Y;
    odom.pose.pose.position.z = 0.0;
    //姿态通过z轴的转角 转换成四元数
    odom.pose.pose.orientation = odom_quat;

    //设置速度
    odom.twist.twist.linear.x = Robot_Vel.X;
    odom.twist.twist.linear.y = Robot_Vel.Y;
    odom.twist.twist.angular.z = Robot_Vel.Z;

    //根据运动状态设置协方差矩阵
    if(Robot_Vel.X == 0 && Robot_Vel.Y == 0 && Robot_Vel.Z == 0)
    {
        memcpy(&odom.pose.covariance,odom_pose_covariance2,sizeof(odom_pose_covariance2));
        memcpy(&odom.twist.covariance,odom_twist_covariance2,sizeof(odom_twist_covariance2));

    }
    else
    {
        memcpy(&odom.pose.covariance,odom_pose_covariance,sizeof(odom_pose_covariance));
        memcpy(&odom.twist.covariance,odom_twist_covariance,sizeof(odom_twist_covariance));

    }

    odom_publisher.publish(odom);
    
}

/**
 * @brief 发布电压信息
 */
void turn_on_robot::Publish_Voltage()
{
    std_msgs::Float32 voltage_msgs;
    static float Count_Voltage_Pub = 0;

    if(Count_Voltage_Pub++ > 10)
    {
        Count_Voltage_Pub = 0;
        voltage_msgs.data = Power_voltage;
        voltage_publisher.publish(voltage_msgs);
    }
}

/**
 * @brief 计算BCC（块校验字符）校验和
 * @details 通过对数据进行逐位异或运算产生新的校验和
 * @param Counter_Number 参与他校验的数据字节数
 * @param mode 校验模式(0:接收数据 1：发送数据)
 * @return 计算出的校验和 
 */
unsigned char turn_on_robot::Check_Sum(unsigned char Count_Number,unsigned char mode)
{
    unsigned char check_sum = 0;
    const unsigned char* data_ptr = (mode == SEND_DATA_CHECK) ? Send_Data.tx:Receive_Data.rx;
    for(int k = 0 ; k < Count_Number;k++)
    {
        check_sum ^= data_ptr[k];
    }
    return check_sum;
}
    
/**
 * @brief 从串口读取并解析来自下位机的传感器数据
 * @details 采用状态机的方式逐字读取数据 验证帧头 帧尾和校验和
 */
bool turn_on_robot::Get_Sensor_Data()
{
    uint8_t current_byte;
    static int count = 0;

    if(Stm32_Serial.read(&current_byte,1) != 1)
    {

        return false;

    }

    if(count == 0 && current_byte != FRAME_HEADER)
    {

        return false;

    }

    Receive_Data.rx[count] = current_byte;
    count++;

    if(count == 24)
    {
        count = 0;

        if(Receive_Data.rx[23] == FRAME_TAIL)
        {
            if(Check_Sum(22,READ_DATA_CHECK) == Receive_Data.rx[22])
            {
                // --- 数据解析 ---
                Robot_Vel.X = Odom_Trans(Receive_Data.rx[2], Receive_Data.rx[3]);
                Robot_Vel.Y = Odom_Trans(Receive_Data.rx[4], Receive_Data.rx[5]);
                Robot_Vel.Z = Odom_Trans(Receive_Data.rx[6], Receive_Data.rx[7]);

                // IMU Data
                Mpu6050_Data.accele_x_data = Bytes_To_Short(Receive_Data.rx[8], Receive_Data.rx[9]);
                Mpu6050_Data.accele_y_data = Bytes_To_Short(Receive_Data.rx[10], Receive_Data.rx[11]);
                Mpu6050_Data.accele_z_data = Bytes_To_Short(Receive_Data.rx[12], Receive_Data.rx[13]);
                Mpu6050_Data.gyros_x_data = Bytes_To_Short(Receive_Data.rx[14], Receive_Data.rx[15]);
                Mpu6050_Data.gyros_y_data = Bytes_To_Short(Receive_Data.rx[16], Receive_Data.rx[17]);
                Mpu6050_Data.gyros_z_data = Bytes_To_Short(Receive_Data.rx[18], Receive_Data.rx[19]);

                // 将原始IMU数据转换为标准单位
                Mpu6050.linear_acceleration.x = Mpu6050_Data.accele_x_data / ACCEl_RATIO;
                Mpu6050.linear_acceleration.y = Mpu6050_Data.accele_y_data / ACCEl_RATIO;
                Mpu6050.linear_acceleration.z = Mpu6050_Data.accele_z_data / ACCEl_RATIO;
                Mpu6050.angular_velocity.x = Mpu6050_Data.gyros_x_data * GYROSCOPE_RATIO;
                Mpu6050.angular_velocity.y = Mpu6050_Data.gyros_y_data * GYROSCOPE_RATIO;
                Mpu6050.angular_velocity.z = Mpu6050_Data.gyros_z_data * GYROSCOPE_RATIO;

                // 电池电压 (从 mV 转换为 V)
                Power_voltage = Bytes_To_Short(Receive_Data.rx[20], Receive_Data.rx[21]) / 1000.0f;

                return true; 


            }



        }

    }

    return false;

}

/**
 * @brief 主循环控制
 * @details 循环调用 用于获取传感器数据 计算里程计 发布话题
 */
void turn_on_robot::Control()
{
    while (ros::ok())
    {
        if(Get_Sensor_Data())
        {
            _Now = ros::Time::now();
            if(_Last_Time.is_zero()) _Last_Time = _Now;

            Sampling_Time = (_Now - _Last_Time).toSec();

            Robot_Vel.X *= odom_x_scale;
            Robot_Vel.Y *= odom_y_scale;
            Robot_Vel.Z *= (Robot_Vel.Z >= 0) ? odom_z_scale_positive :odom_z_scale_negative;

            double dx = (Robot_Vel.X * cos(Robot_Pos.Z)- Robot_Vel.Y * sin(Robot_Pos.Z)) * Sampling_Time;
            double dy = (Robot_Vel.X * sin(Robot_Pos.Z) + Robot_Vel.Y * cos(Robot_Pos.Z)) * Sampling_Time;
            double dz = Robot_Vel.Z * Sampling_Time;
            
            Robot_Pos.X += dx;
            Robot_Pos.Y += dy;
            Robot_Pos.Z += dz;


            //计算姿态角
            Quaternion_Solution(Mpu6050.angular_velocity.x,Mpu6050.angular_velocity.y,Mpu6050.angular_velocity.z,
                                Mpu6050.linear_acceleration.x,Mpu6050.linear_acceleration.y,Mpu6050.linear_acceleration.z);

            Publish_Odom();
            Publish_ImuSensor();
            Publish_Voltage();

            _Last_Time = _Now;


        }
        ros::spinOnce();

    }
    
}
/**
 * @brief 构造函数
 */
turn_on_robot::turn_on_robot() : Sampling_Time(0),Power_voltage(0)
{

    memset(&Robot_Pos,0,sizeof(Robot_Pos));
    memset(&Robot_Vel,0,sizeof(Robot_Vel));
    memset(&Receive_Data,0,sizeof(Receive_Data));
    memset(&Send_Data,0,sizeof(Send_Data));
    memset(&Mpu6050_Data,0,sizeof(Mpu6050_Data));

    ros::NodeHandle private_nh("~");

    private_nh.param<std::string>("usart_port_name", usart_port_name, "/dev/ttyACM0");
    private_nh.param<int>("serial_baud_rate", serial_baud_rate, 115200);
    private_nh.param<std::string>("odom_frame_id", odom_frame_id, "odom_combined");
    private_nh.param<std::string>("robot_frame_id", robot_frame_id, "base_footprint");
    private_nh.param<std::string>("gyro_frame_id", gyro_frame_id, "gyro_link");
    private_nh.param<float>("odom_x_scale", odom_x_scale, 1.0);
    private_nh.param<float>("odom_y_scale", odom_y_scale, 1.0);
    private_nh.param<float>("odom_z_scale_positive", odom_z_scale_positive, 1.0);
    private_nh.param<float>("odom_z_scale_negative", odom_z_scale_negative, 1.0);

    voltage_publisher = n.advertise<std_msgs::Float32>("PowerVoltage",10);
    odom_publisher = n.advertise<nav_msgs::Odometry>("odom",50);
    imu_publisher = n.advertise<sensor_msgs::Imu>("/imu/imu_raw",20);

    Cmd_Vel_Sub = n.subscribe("cmd_vel",100,&turn_on_robot::Cmd_Vel_Callback,this);

    ROS_INFO_STREAM("ROS node initialized, attempting to open serial port");

    try
    {
        Stm32_Serial.setPort(usart_port_name);
        Stm32_Serial.setBaudrate(serial_baud_rate);
        serial::Timeout _time = serial::Timeout::simpleTimeout(1000);
        Stm32_Serial.setTimeout(_time);
        Stm32_Serial.open();
    }
    catch(serial::IOException& e)
    {
        ROS_ERROR_STREAM("Failed to open serial port. Please check connection Erroe: " << e.what());
    }
    
    if(Stm32_Serial.isOpen())
    {
        ROS_INFO_STREAM("Serial port opened successfully");
    }
}

/**
 * @brief 析构函数
 * @details 在对象销毁前 发送停止指令并关闭串口
 */
turn_on_robot::~turn_on_robot()
{

    Send_Data.tx[0] = FRAME_HEADER;
    Send_Data.tx[1] = 0;
    Send_Data.tx[2] = 0;
    Send_Data.tx[3] = 0; // linear.x = 0
    Send_Data.tx[4] = 0;
    Send_Data.tx[5] = 0; // linear.y = 0
    Send_Data.tx[6] = 0;
    Send_Data.tx[7] = 0; // angular.z = 0
    Send_Data.tx[8] = 0;
    Send_Data.tx[9] = Check_Sum(9, SEND_DATA_CHECK);
    Send_Data.tx[10] = FRAME_TAIL;

    try
    {
        Stm32_Serial.write(Send_Data.tx, sizeof(Send_Data.tx));
    }
    catch (serial::IOException& e)
    {
        ROS_ERROR_STREAM("Failed to send stop command. " << e.what());
    }

    Stm32_Serial.close();
    ROS_INFO_STREAM("Shutting down and closing serial port.");

}





