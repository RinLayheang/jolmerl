// Profile pictures. Users only type a name and a password, so we draw a cute
// animal for them. The animal and the colors come from the username, so the
// same name always gets the same picture. Nothing is saved.
#include "AvatarRoutes.h"

#include <cctype>
#include <cstdint>
#include <string>

using namespace std;

namespace
{
// Turn the username into a number (the same name gives the same number).
uint32_t hashName(const string& name)
{
    uint32_t hash = 2166136261u;
    for (char ch : name) {
        hash ^= static_cast<unsigned char>(tolower(static_cast<unsigned char>(ch)));
        hash *= 16777619u;
    }
    return hash;
}

// Two eyes with a small white shine, and pink cheeks.
string eyes(int y = 54, int gap = 13)
{
    string out;
    for (int side : {-1, 1}) {
        const int x = 50 + side * gap;
        out += "<circle cx='" + to_string(x) + "' cy='" + to_string(y) + "' r='4.6' fill='#2b2b3a'/>";
        out += "<circle cx='" + to_string(x + 1) + "' cy='" + to_string(y - 2) + "' r='1.6' fill='#fff'/>";
    }
    return out;
}

string cheeks(int y = 64)
{
    return "<circle cx='30' cy='" + to_string(y) + "' r='4.6' fill='#ff8fa3' opacity='.55'/>"
           "<circle cx='70' cy='" + to_string(y) + "' r='4.6' fill='#ff8fa3' opacity='.55'/>";
}

// A small happy mouth.
string smile(int y = 64)
{
    return "<path d='M44 " + to_string(y) + " Q50 " + to_string(y + 6) + " 56 " + to_string(y) +
           "' stroke='#2b2b3a' stroke-width='2.2' fill='none' stroke-linecap='round'/>";
}

string dot(const string& x, const string& y, const string& r, const string& color)
{
    return "<circle cx='" + x + "' cy='" + y + "' r='" + r + "' fill='" + color + "'/>";
}

string oval(const string& x, const string& y, const string& rx, const string& ry, const string& color)
{
    return "<ellipse cx='" + x + "' cy='" + y + "' rx='" + rx + "' ry='" + ry + "' fill='" + color + "'/>";
}

string shape(const string& points, const string& color)
{
    return "<polygon points='" + points + "' fill='" + color + "'/>";
}

// The animals. Each one is drawn on a 100 x 100 picture.
string animal(int kind, int tone)
{
    // Slightly different fur colors for the animals that can have more than one.
    static const char* cat[] = {"#f6b26b", "#b9bcc7", "#4a4a5a", "#f3e5d0"};
    static const char* bear[] = {"#b98558", "#8d6a4f", "#d9a877", "#6f5a4a"};
    switch (kind) {
    case 0: { // cat
        const string fur = cat[tone % 4];
        return shape("22,44 26,12 46,30", fur) + shape("78,44 74,12 54,30", fur) +
               shape("28,38 30,22 40,31", "#ffb3c1") + shape("72,38 70,22 60,31", "#ffb3c1") +
               oval("50", "58", "31", "27", fur) + eyes(55, 13) + cheeks(65) +
               shape("47,61 53,61 50,65", "#ff7f97") + smile(66) +
               "<path d='M18 60h10M18 67l9-2M82 60H72M82 67l-9-2' stroke='#2b2b3a' stroke-width='1.4' stroke-linecap='round'/>";
    }
    case 1: { // bear
        const string fur = bear[tone % 4];
        return dot("27", "29", "11", fur) + dot("73", "29", "11", fur) +
               dot("27", "29", "5.5", "#e8c9a6") + dot("73", "29", "5.5", "#e8c9a6") +
               oval("50", "57", "30", "28", fur) + oval("50", "66", "13", "10", "#f1dcc0") +
               eyes(52, 13) + cheeks(64) + oval("50", "62", "5", "3.6", "#2b2b3a") +
               "<path d='M50 65v3M45 70q5 4 10 0' stroke='#2b2b3a' stroke-width='2' fill='none' stroke-linecap='round'/>";
    }
    case 2: { // rabbit
        const string fur = tone % 2 ? "#f4f1ec" : "#e6d3c0";
        return oval("38", "24", "8.5", "21", fur) + oval("62", "24", "8.5", "21", fur) +
               oval("38", "25", "4", "15", "#ffb3c1") + oval("62", "25", "4", "15", "#ffb3c1") +
               oval("50", "60", "29", "26", fur) + eyes(57, 12) + cheeks(66) +
               oval("50", "63", "3.6", "2.6", "#ff7f97") + smile(66) +
               "<rect x='47.5' y='70' width='5' height='5.5' rx='1.2' fill='#fff' stroke='#d9d4cc' stroke-width='.8'/>";
    }
    case 3: { // fox
        return shape("20,48 22,12 46,30", "#ee7b30") + shape("80,48 78,12 54,30", "#ee7b30") +
               shape("26,38 25,21 38,30", "#3b2a25") + shape("74,38 75,21 62,30", "#3b2a25") +
               oval("50", "58", "31", "26", "#ee7b30") +
               "<path d='M19 62q14 22 31 22t31-22q-14 6-31 6t-31-6z' fill='#fff7ee'/>" +
               eyes(53, 14) + cheeks(64) + oval("50", "65", "4.6", "3.4", "#2b2b3a") +
               "<path d='M45 71q5 4 10 0' stroke='#2b2b3a' stroke-width='2' fill='none' stroke-linecap='round'/>";
    }
    case 4: { // panda
        return dot("26", "29", "11", "#2b2b3a") + dot("74", "29", "11", "#2b2b3a") +
               oval("50", "57", "30", "28", "#ffffff") +
               "<ellipse cx='37' cy='54' rx='8' ry='10.5' transform='rotate(25 37 54)' fill='#2b2b3a'/>"
               "<ellipse cx='63' cy='54' rx='8' ry='10.5' transform='rotate(-25 63 54)' fill='#2b2b3a'/>" +
               dot("37", "54", "3.6", "#fff") + dot("63", "54", "3.6", "#fff") +
               dot("38", "54.5", "1.9", "#2b2b3a") + dot("62", "54.5", "1.9", "#2b2b3a") +
               cheeks(68) + oval("50", "64", "4.4", "3", "#2b2b3a") +
               "<path d='M45 69q5 4 10 0' stroke='#2b2b3a' stroke-width='2' fill='none' stroke-linecap='round'/>";
    }
    case 5: { // frog
        const string skin = tone % 2 ? "#6cc08b" : "#8ccf5f";
        return oval("50", "62", "33", "25", skin) + dot("33", "36", "12", skin) + dot("67", "36", "12", skin) +
               dot("33", "36", "8", "#fff") + dot("67", "36", "8", "#fff") +
               dot("34", "37", "4.2", "#2b2b3a") + dot("66", "37", "4.2", "#2b2b3a") +
               dot("35.4", "35.2", "1.4", "#fff") + dot("67.4", "35.2", "1.4", "#fff") +
               cheeks(66) + dot("44", "58", "1.3", "#2f7d4f") + dot("56", "58", "1.3", "#2f7d4f") +
               "<path d='M34 68q16 12 32 0' stroke='#2b2b3a' stroke-width='2.2' fill='none' stroke-linecap='round'/>";
    }
    case 6: { // penguin
        return oval("50", "58", "30", "30", "#33384d") + oval("50", "63", "21", "22", "#ffffff") +
               eyes(52, 11) + cheeks(62) + shape("44,58 56,58 50,66", "#ffa53a") +
               oval("22", "70", "6", "11", "#33384d") + oval("78", "70", "6", "11", "#33384d");
    }
    default: { // owl
        return shape("24,40 22,14 44,28", "#9b6b4a") + shape("76,40 78,14 56,28", "#9b6b4a") +
               oval("50", "58", "31", "29", "#b27c57") + oval("50", "68", "18", "15", "#e8cfb0") +
               dot("37", "50", "11.5", "#fff") + dot("63", "50", "11.5", "#fff") +
               dot("38", "51", "5.4", "#2b2b3a") + dot("62", "51", "5.4", "#2b2b3a") +
               dot("39.8", "49", "1.8", "#fff") + dot("63.8", "49", "1.8", "#fff") +
               shape("46,59 54,59 50,67", "#ffa53a") + cheeks(66);
    }
    }
}
}

// Make the SVG picture for a username.
string avatarSvg(const string& username)
{
    static const char* backgrounds[] = {"#ffe3ec", "#dff1ff", "#e4f7e1", "#fff1cf", "#ece4ff", "#ffe6d6"};
    const uint32_t hash = hashName(username);
    const int kind = static_cast<int>(hash % 8);
    const int tone = static_cast<int>((hash / 8) % 4);
    const string background = backgrounds[(hash / 32) % 6];
    return "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100' role='img' aria-label='Profile picture'>"
           "<rect width='100' height='100' fill='" + background + "'/>" +
           "<circle cx='50' cy='50' r='50' fill='#fff' opacity='.18'/>" + animal(kind, tone) + "</svg>";
}

// Connect /avatar/<name> to the picture.
void registerAvatarRoutes(crow::SimpleApp& app)
{
    CROW_ROUTE(app, "/avatar/<string>")
    ([](const string& name) {
        // The name is only used to pick the animal. It is never put in the picture.
        crow::response response(200, avatarSvg(name.substr(0, 64)));
        response.set_header("Content-Type", "image/svg+xml");
        response.set_header("Cache-Control", "public, max-age=86400");
        return response;
    });
}
