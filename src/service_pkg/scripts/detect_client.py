#! /usr/bin/env python3

import rospy
from service_pkg.srv import *


if __name__=="__main__":
    rospy.init_node("client_py_node")

    client=rospy.ServiceProxy("detect",detect_char)

    rospy.wait_for_service("detect")


    req=detect_charRequest()

    req=1

    resp=client.call(req)

    rospy.loginfo("显示结果：%s",resp)