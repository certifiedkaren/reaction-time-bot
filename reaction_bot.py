import pyautogui
from mss import mss
import mss.tools
from time import perf_counter


# human benchmark 
x = 245
y = 484

r = 75
g = 219
b = 106
with mss.mss() as sct:
    monitor = {"top":y, "left":x, "width":1, "height":1}
    while True:
        sct_img = sct.grab(monitor)
        pixel = sct_img.pixel(0,0)

        if pixel == (r,g,b):
            pyautogui.click()
            break