"""Live webcam test of the plank detector: draws boxes above a 0.70 confidence threshold. Press q to quit."""
import os
import cv2
from ultralytics import YOLO

# Initialize the YOLO model
model_path = os.environ.get('MODEL_PATH', 'runs/detect/train/weights/best.pt')
model = YOLO(model_path)  # load a custom model

# Threshold for detection
threshold = 0.70

# Initialize the camera
cap = cv2.VideoCapture(0)  # 0 for the default camera, change to a different number if you have multiple cameras

# Check if the camera opened successfully
if not cap.isOpened():
    print("Error: Could not open camera.")
    exit()

# Main loop
while True:
    # Capture frame-by-frame
    ret, frame = cap.read()
    if not ret:
        print("Error: Failed to capture frame.")
        break

    # Detect objects in the frame
    results = model(frame)[0]

    # Draw bounding boxes and labels on the frame
    for result in results.boxes.data.tolist():
        x1, y1, x2, y2, score, class_id = result

        if score > threshold:
            cv2.rectangle(frame, (int(x1), int(y1)), (int(x2), int(y2)), (0, 255, 0), 4)
            cv2.putText(frame, results.names[int(class_id)].upper(), (int(x1), int(y1 - 10)),
                        cv2.FONT_HERSHEY_SIMPLEX, 1.3, (0, 255, 0), 3, cv2.LINE_AA)

    # Display the frame
    cv2.imshow('Object Detection', frame)

    # Check for 'q' key press to exit
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

# Release the camera and close all OpenCV windows
cap.release()
cv2.destroyAllWindows()