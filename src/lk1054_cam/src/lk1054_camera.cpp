#include <ros/ros.h>
#include <sensor_msgs/Image.h>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>

int main(int argc, char** argv)
{
    ros::init(argc, argv, "lk1054_camera_simple");
    ros::NodeHandle nh;

    ros::Publisher pub = nh.advertise<sensor_msgs::Image>("lk1054/image_raw", 10);

    cv::VideoCapture cap("/dev/video2", cv::CAP_V4L2);
    if(!cap.isOpened()){
        ROS_ERROR("无法打开摄像头");
        return -1;
    }

    cv::Mat frame;
    ros::Rate rate(30);
    while(ros::ok()){
        cap >> frame;
        if(frame.empty()) continue;

        pub.publish(cv_bridge::CvImage(std_msgs::Header(), "bgr8", frame).toImageMsg());

        ros::spinOnce();
        rate.sleep();
    }

    cap.release();
    return 0;
}