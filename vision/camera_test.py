"""Grab one webcam frame and show it scaled down (camera check before running the detector)."""
import cv2

cap = cv2.VideoCapture(0)

if not cap.isOpened():
    print("Error: Could not open camera.")
    exit()

ret, frame = cap.read()
if ret:
    zoom_out_factor = 0.1  # scale the frame down to 10%
    
    zoomed_out = cv2.resize(frame, None, fx=zoom_out_factor, fy=zoom_out_factor)

    cv2.imshow("Zoomed Out", zoomed_out)
    cv2.waitKey(0)

cap.release()
cv2.destroyAllWindows()
