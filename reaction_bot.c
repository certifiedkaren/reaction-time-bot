#include <stdio.h>
#include <windows.h>

int main(void)
{
    HDC hdc = GetDC(NULL);
    while (1)
    {
        COLORREF color = GetPixel(hdc, 484, 245);
        int r = GetRValue(color);
        int g = GetGValue(color);
        int b = GetBValue(color);

        if (r == 75 && g == 219 && b == 106)
        {
            INPUT input = {0};
            input.type = INPUT_MOUSE;
            input.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
            SendInput(1, &input, sizeof(INPUT));
            input.mi.dwFlags = MOUSEEVENTF_LEFTUP;
            SendInput(1, &input, sizeof(INPUT));
            break;
        }
    }
    ReleaseDC(NULL, hdc);
    return 0;
}