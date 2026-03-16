#include <stdlib.h>
#include <windows.h>

int main(void)
{
    const int x = 484;
    const int y = 245;
    const int width = 1;
    const int height = 1;

    HDC hdc = GetDC(NULL);
    HDC hdc_mem = CreateCompatibleDC(hdc);
    void *pBits = NULL;

    BITMAPINFO bmi;
    memset(&bmi, 0, sizeof(BITMAPINFO));
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    HBITMAP hBitmap = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, (void **)&pBits, NULL, 0);

    HBITMAP hOldBitmap = (HBITMAP)SelectObject(hdc_mem, hBitmap);
    SelectObject(hdc_mem, hBitmap);
    while (1)
    {
        BitBlt(hdc_mem, 0, 0, 1, 1, hdc, x, y, SRCCOPY);
        unsigned char *pixels = (unsigned char *)pBits;
        unsigned char b = pixels[0];
        unsigned char g = pixels[1];
        unsigned char r = pixels[2];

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
    SelectObject(hdc_mem, hOldBitmap);
    DeleteObject(hBitmap);
    DeleteDC(hdc_mem);
    ReleaseDC(NULL, hdc);
    return 0;
}