"""Train the plank detector (YOLOv8n, 100 epochs), as done in March 2025."""
from ultralytics import YOLO

model = YOLO("yolov8n.pt")  # COCO-pretrained nano model
model.train(data="data.yaml", epochs=100)
