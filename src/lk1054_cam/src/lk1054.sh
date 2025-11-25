#!/bin/bash

# ========= 自动激活 conda 环境 =========
# 初始化 conda
source ~/miniconda3/etc/profile.d/conda.sh

# 激活你现在使用的环境：python
conda activate python

echo "已自动激活 conda 环境：$CONDA_DEFAULT_ENV"


# ========= 摄像头路径 =========
DEVICE="/dev/v4l/by-id/usb-LRCP_720P_LRCP_720P_LRCP_720P-video-index0"


# ========= 在已激活的 conda 环境中运行 Python =========
python3 - << EOF
import cv2

device = "$DEVICE"
print("尝试打开摄像头：", device)

cap = cv2.VideoCapture(device)

if not cap.isOpened():
    print("❌ 无法打开摄像头：", device)
    exit(1)

print("✅ 摄像头打开成功！按 Ctrl+c 退出 ")

while True:
    ret, frame = cap.read()
    if not ret:
        print("无法读取帧")
        break

    cv2.imshow("LRCP 720P Camera", frame)

    if cv2.waitKey(1) & 0xFF == 27:  # ESC退出
        break

cap.release()
cv2.destroyAllWindows()
EOF