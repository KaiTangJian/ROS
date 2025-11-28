#! /usr/bin/env python3
import rospy
from std_msgs.msg import String

if __name__=="__main__":
    rospy.init_node("talker_py_node")
    pub=rospy.Publisher("talker",String,queue_size=10)

    mymsg=String()

    count=0
    rate=rospy.Rate(10)
    while not rospy.is_shutdown():
        mymsg.data="hello"+str(count)
        pub.publish(mymsg)
        rate.sleep()
        rospy.loginfo("talker发布数据:%s",mymsg.data)
        count+=1 