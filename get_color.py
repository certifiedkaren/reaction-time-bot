import mss
import keyboard
import time

def get_pixel_color():
    with mss.mss() as sct:
        import pyautogui 
        x, y = pyautogui.position()
        
        monitor = {"top": y, "left": x, "width": 1, "height": 1}
        img = sct.grab(monitor)
        
        bgra = img.pixel(0, 0)
        rgb = (bgra[0], bgra[1], bgra[2])
        
        print(f"Pos: ({x}, {y}) | RGB: {rgb}")

print("--- Color Picker ---")
print("Hover and press 'g'. Press ESC to quit.")

while True:
    if keyboard.is_pressed('g'):
        get_pixel_color()
        time.sleep(0.3) 
    
    if keyboard.is_pressed('esc'):
        break