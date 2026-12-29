// Build a native 320-mode IIgs screen from the cabinet marquee and key guide.
// Input is the P6 stream from dwebp. Output is one bank-$01 SHR page ($2000..$9fff).
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {
constexpr int width = 320, height = 200;
using Pen = uint8_t;
enum : Pen { white, black, yellow, red, blue, gray };
// $0RGB. Reserve the intermediate shades for the fine lines in the marquee.
constexpr uint16_t palette[] = {
    0xfff, 0x000, 0xfd4, 0xe12, 0x6ae, 0xccc, 0x333, 0x666,
    0x999, 0x431, 0x981, 0xcb2, 0x601, 0xa11, 0x246, 0x478,
};
Pen screen[height][width] = {};

Pen nearest(double r, double g, double b) {
    double best = 1e9;
    Pen pen = white;
    for (Pen i = 0; i < 16; ++i) {
        const int rgb = palette[i];
        double dr = r - 17 * (rgb >> 8);
        double dg = g - 17 * (rgb >> 4 & 15);
        double db = b - 17 * (rgb & 15);
        double d = 3*dr*dr + 4*dg*dg + 2*db*db;
        if (d < best) {
            best = d;
            pen = i;
        }
    }
    return pen;
}

// Lanczos-2, with distances measured in output pixels. Keep the original
// proportions and trim only the white margins and the gray edge of the scan.
double weight(double distance) {
    if (std::abs(distance) >= 2) return 0;
    if (std::abs(distance) < 1e-8) return 1;
    double x = distance * 3.141592653589793;
    return 2 * std::sin(x) * std::sin(x/2) / (x*x);
}

void marquee(std::istream &in) {
    std::string magic;
    int w, h, max;
    if (!(in >> magic >> w >> h >> max) || magic != "P6" || w != 1000 ||
        h != 368 || max != 255 || in.get() != '\n')
        throw std::runtime_error("expected the 1000x368 RGB marquee from dwebp");
    std::vector<uint8_t> rgb(3*w*h);
    if (!in.read(reinterpret_cast<char *>(rgb.data()), rgb.size()))
        throw std::runtime_error("incomplete marquee");

    constexpr double scale = 314.0 / 1000;
    constexpr int left = 3, top = -4;
    for (int y = 0; y < 105; ++y) {
        double cy = (y + 0.5 - top)/scale - 0.5;
        for (int x = 4; x < width-4; ++x) {
            double cx = (x + 0.5 - left)/scale - 0.5;
            double sum = 0, r = 0, g = 0, b = 0;
            for (int j = int(cy)-6; j <= int(cy)+7; ++j) {
                double wy = weight((j-cy)*scale);
                for (int i = std::max(2, int(cx)-6); i <= std::min(w-3, int(cx)+7); ++i) {
                    double k = wy * weight((i-cx)*scale);
                    const uint8_t *p = rgb.data() + 3*(j*w+i);
                    r += k*p[0];
                    g += k*p[1];
                    b += k*p[2];
                    sum += k;
                }
            }
            screen[y][x] = nearest(r/sum, g/sum, b/sum);
        }
    }
}

// Draw directly on the SHR pixel grid, high bit on the left. The Open
// Apple symbol (@) extends one pixel above and below the seven-row type.
struct Glyph {
    char code;
    int width;
    uint16_t bits[9];
    int rows = 7;
};
constexpr Glyph font[] = {
    {' ',3,{}},                           {'/',5,{1,1,2,4,8,16,16}},
    {'+',5,{0,4,4,31,4,4,0}},            {'@',9,{12,24,238,273,258,258,257,130,108},9},
    {'^',7,{8,28,62,127,8,8,8}},         {'v',7,{8,8,8,127,62,28,8}},
    {'<',7,{8,24,56,127,56,24,8}},       {'>',7,{8,12,14,127,14,12,8}},
    {'1',5,{4,12,4,4,4,4,31}},           {'2',5,{14,17,1,2,4,8,31}},
    {'4',5,{2,6,10,18,31,2,2}},          {'5',5,{31,16,30,1,1,17,14}},
    {'6',5,{6,8,16,30,17,17,14}},        {'8',5,{14,17,17,14,17,17,14}},
    {'A',5,{14,17,17,31,17,17,17}},      {'B',5,{30,17,17,30,17,17,30}},
    {'C',5,{14,17,16,16,16,17,14}},      {'D',5,{30,17,17,17,17,17,30}},
    {'E',4,{15,8,8,14,8,8,15}},          {'G',5,{14,17,16,23,17,17,14}},
    {'H',5,{17,17,17,31,17,17,17}},      {'I',3,{7,2,2,2,2,2,7}},
    {'J',5,{7,2,2,2,2,18,12}},           {'K',5,{17,18,20,24,20,18,17}},
    {'L',4,{8,8,8,8,8,8,15}},            {'M',5,{17,27,21,21,17,17,17}},
    {'N',5,{17,25,25,21,19,19,17}},      {'O',5,{14,17,17,17,17,17,14}},
    {'P',5,{30,17,17,30,16,16,16}},      {'Q',5,{14,17,17,17,21,18,13}},
    {'R',5,{30,17,17,30,20,18,17}},      {'S',5,{15,16,16,14,1,1,30}},
    {'T',5,{31,4,4,4,4,4,4}},            {'U',5,{17,17,17,17,17,17,14}},
    {'V',5,{17,17,17,17,17,10,4}},       {'W',5,{17,17,17,21,21,21,10}},
    {'Y',5,{17,17,10,4,4,4,4}},
};

const Glyph &glyph(char code) {
    for (const auto &g : font) if (g.code == code) return g;
    throw std::runtime_error("missing title glyph");
}

void rect(int x, int y, int w, int h, Pen pen) {
    if (x < 0 || y < 0 || x+w > width || y+h > height)
        throw std::runtime_error("title element outside the screen");
    for (int row = y; row < y+h; ++row) std::fill_n(screen[row]+x, w, pen);
}

void box(int x, int y, int w, int h, Pen pen) {
    rect(x+1, y, w-2, h, pen);
    rect(x, y+1, w, h-2, pen);
}

// Center within the given field, or align at x for free-standing text.
void label(int x, int y, int field, std::string_view text, Pen pen, int stroke=1, int gap=1) {
    if (field) {
        int span = -gap;
        for (char c : text) span += glyph(c).width + stroke-1 + gap;
        if (span > field) throw std::runtime_error("title label too wide: " + std::string(text));
        x += (field-span)/2;
    }
    for (char c : text) {
        const auto &g = glyph(c);
        int top = y + (7-g.rows)/2;
        for (int j = 0; j < g.rows; ++j)
            for (int i = 0; i < g.width; ++i)
                if (g.bits[j] & (1 << (g.width-1-i))) rect(x+i, top+j, stroke, 1, pen);
        x += g.width + stroke-1 + gap;
    }
}

void panel(int x, int w, Pen color, std::string_view name) {
    box(x+1, 107, w, 71, black);
    box(x, 106, w, 71, black);
    box(x+1, 107, w-2, 13, color);
    rect(x+1, 121, w-2, 54, white);
    label(x, 110, w, name, color == red ? white : black, 2, 2);
}

void command(int x, int row, int keyWidth, std::string_view key, std::string_view name) {
    int y = 123 + row*13;
    box(x, y, keyWidth, 11, black);
    label(x, y+2, keyWidth, key, white, 1, key.front() == '@' ? 2 : 1);
    label(x+keyWidth+3, y+2, 0, name, black);
}

void cluster(int center, std::string_view keys, std::string_view name, bool keypad=false) {
    // Up, left, right, down. The keypad's 2 sits below the 4 and 6.
    constexpr int dx[] = {0,-12,12,0};
    constexpr int padY[] = {124,135,135,146};
    for (int i = 0; i < 4; ++i) {
        int x = center + dx[i] - 5;
        int y = keypad ? padY[i] : (i ? 142 : 128);
        box(x, y, 11, 13, black);
        rect(x+1, y+1, 9, 10, white);
        rect(x+1, y+10, 9, 1, gray);
        label(x, y+2, 11, keys.substr(i,1), black);
    }
    label(center-17, 161, 35, name, black);
}

void controls() {
    panel(5, 81, yellow, "GAME");
    command(9, 0, 21, "5/C", "ADD COIN");
    command(9, 1, 21, "1", "1 PLAYER");
    command(9, 2, 21, "2", "2 PLAYERS");
    command(9, 3, 21, "ESC", "PAUSE");

    panel(91, 119, blue, "STEERING");
    cluster(111, "^<>v", "ARROWS");
    cluster(150, "WADS", "WASD");
    cluster(189, "8462", "KEYPAD", true);

    panel(215, 99, red, "SHORTCUTS");
    command(219, 0, 37, "CTRL+J", "JOYSTICK");
    command(219, 1, 37, "CTRL+K", "KEYBOARD");
    command(219, 2, 37, "CTRL+S", "SKIP LEVEL");
    command(219, 3, 37, "@+Q", "QUIT");

    label(0, 186, width, "PRESS ANY KEY", black, 2, 2);
    for (int side : {-1, 1}) {
        for (int n = 0; n < 5; ++n) {
            int x = 160 + side*(72+12*n);
            box(x-2, 187, 5, 5, black);
            box(x-1, 188, 3, 3, yellow);
        }
        for (int i = 0; i < 5; ++i) rect(160+side*(56+i), 189-i, 1, 1+2*i, red);
    }
}
} // namespace

int main(int argc, char **argv) try {
    if (argc != 2) throw std::runtime_error("usage: title output.shr < marquee.ppm");
    marquee(std::cin);
    controls();
    std::array<uint8_t, 32768> page{};  // All SCBs select palette 0.
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; x += 2)
            page[y*160+x/2] = screen[y][x] << 4 | screen[y][x+1];
    for (int i = 0; i < 16; ++i) {
        page[0x7e00+2*i] = palette[i] & 255;
        page[0x7e01+2*i] = palette[i] >> 8;
    }
    std::ofstream out(argv[1], std::ios::binary);
    out.write(reinterpret_cast<const char *>(page.data()), page.size());
    out.close();
    if (!out) throw std::runtime_error("could not write title screen");
} catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
}
