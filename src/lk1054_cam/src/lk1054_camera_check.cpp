#include <ros/ros.h>
#include <sensor_msgs/Image.h>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>

int main(int argc, char** argv)
{
    ros::init(argc, argv, "lk1054_camera");
    ros::NodeHandle nh;

    ros::Publisher pub = nh.advertise<sensor_msgs::Image>("/lk1054/image_raw", 10);

    // 永久不变的摄像头路径
    std::string device = "/dev/v4l/by-id/usb-LRCP_720P_LRCP_720P_LRCP_720P-video-index0";

    // 打开摄像头
    cv::VideoCapture cap(device, cv::CAP_V4L2);
    if (!cap.isOpened())
    {
        ROS_ERROR("无法打开摄像头：%s", device.c_str());
        return -1;
    }

    // LK1054 的最佳配置
    cap.set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M','J','P','G'));
    cap.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
    cap.set(cv::CAP_PROP_FRAME_HEIGHT, 720);
    cap.set(cv::CAP_PROP_FPS, 30);

    ROS_INFO("LK1054 摄像头已打开：1280x720 @ 30 FPS");

    cv::Mat frame;
    ros::Rate rate(30);

    while (ros::ok())
    {
        cap >> frame;
        if (frame.empty())
        {
            ROS_WARN("读取到空帧");
            continue;
        }

        std_msgs::Header header;
        header.stamp = ros::Time::now();

        sensor_msgs::ImagePtr msg =
            cv_bridge::CvImage(header, "bgr8", frame).toImageMsg();

        pub.publish(msg);

        ros::spinOnce();
        rate.sleep();
    }

    return 0;
}