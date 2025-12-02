#!/bin/bash

# ========= 自动激活 conda 环境 =========
source ~/miniconda3/etc/profile.d/conda.sh
conda activate python
echo "已自动激活 conda 环境：$CONDA_DEFAULT_ENV"

# ========= 摄像头路径 =========
DEVICE="/dev/v4l/by-id/usb-LRCP_720P_LRCP_720P_LRCP_720P-video-index0"
echo "尝试打开摄像头：$DEVICE"

# ========= 直接调用 Python 测试摄像头是否正常 =========
python3 - << EOF
import cv2

device = "$DEVICE"
print("使用设备：", device)

cap = cv2.VideoCapture(device, cv2.CAP_V4L2)
cap.set(cv2.CAP_PROP_FOURCC, cv2.VideoWriter_fourcc(*"MJPG"))
cap.set(cv2.CAP_PROP_FRAME_WIDTH, 1280)
cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 720)
cap.set(cv2.CAP_PROP_FPS, 30)

if not cap.isOpened():
    print("❌ 摄像头打开失败！")
    exit(1)

print("✅ 摄像头打开成功（Python 测试）。按 Ctrl+C 退出")

while True:
    ok, frame = cap.read()
    if not ok:
        print("⚠ 无法读取帧")
        break
    cv2.imshow("LK1054 720P Camera (Python Test)", frame)
    if cv2.waitKey(1) == 27:
        break

cap.release()
cv2.destroyAllWindows()
EOF