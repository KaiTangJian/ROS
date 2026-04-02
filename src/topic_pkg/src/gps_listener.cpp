#include "ros/ros.h"
#include "topic_pkg/gps.h"
#include "sstream"

void listener_callback(const topic_pkg::gps::ConstPtr &msg)
{

    ROS_INFO("I heard: state=%s, x=%.2f, y=%.2f", msg->state.c_str(), msg->x, msg->y);

}



int main(int argc,char* argv[])
{
    ros::init(argc,argv,"listener_cpp_node");
    ros::NodeHandle nh;
    ros::Subscriber sub=nh.subscribe<topic_pkg::gps>("talker",10,listener_callback);
    ros::spin();
    return 0;

}