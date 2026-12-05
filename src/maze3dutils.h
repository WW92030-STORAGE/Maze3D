#ifndef MAZE3D_UTILS_NORMALEXISTING_SSSSDIGIUUHDGOWIYU
#define MAZE3D_UTILS_NORMALEXISTING_SSSSDIGIUUHDGOWIYU

#include <vector>
#include <cstdint>
#include <cmath>
#include <string>
#include <algorithm>
#include <random>
#include <array>


// your code here

const float SQUARE_FOV = 2 * atan(0.5);

constexpr bool isFloatZero(float f) {
	constexpr float E = 1e-5;
	return -E < f && f < E;
}

constexpr bool isFloatNonpositive(float f) {
	constexpr float E = 1e-5;
	return f < E; 
}

constexpr bool isZeroOne(float f) {
	return isFloatZero(f) || isFloatZero(f - 1);
}

inline float normalizeAngle(float f) {
	constexpr float TAU = 2.0f * M_PI;
	float g = fmod(f, TAU);
	if (g < -M_PI) g += TAU;
	if (g > M_PI) g -= TAU;
	return g;
}

// UTILS

std::mt19937 Maze3dPRNG(rand());
void seedMaze3dPRNG(uint64_t seed) {
	Maze3dPRNG = std::mt19937(seed);
}
int randint(int a, int b) {
	std::uniform_int_distribution<int> xx(a, b);
	return xx(Maze3dPRNG);
}
float rand01() {
	std::uniform_real_distribution<float> rr(0.0f, 1.0f);
	return rr(Maze3dPRNG);
}

std::string u8tohex(uint8_t x) {
	std::string res = "xx";
	uint8_t unit = x & 15;
	res[1] = (unit >= 10) ? ('A' + (unit - 10)) : ('0' + unit);
	x>>=4;
	res[0] = (x >= 10) ? ('A' + (x - 10)) : ('0' + x);
	return res;
}

uint32_t rgb32(uint8_t r, uint8_t g, uint8_t b) {
	return 255 | ((uint32_t)(r)<<24) | ((uint32_t)(g)<<16) | ((uint32_t)(b)<<8);
}

std::array<uint8_t, 4> decodeRGBA(uint32_t x) {
	return {(uint8_t)(x>>24), (uint8_t)((x>>16)&255), (uint8_t)((x>>8)&255), (uint8_t)(x&255)};
}

uint32_t rgba(std::array<uint8_t, 4> x) {
	return (uint32_t)(x[3]) | ((uint32_t)(x[0])<<24) | ((uint32_t)(x[1])<<16) | ((uint32_t)(x[2])<<8);
}

uint32_t blend(uint32_t bg, uint32_t ontop) {
	std::array<uint8_t, 4> bgRGBA = decodeRGBA(bg);
	std::array<uint8_t, 4> ontopRGBA = decodeRGBA(ontop);
	float p = ontopRGBA[3] / 255.0f;
	float q = 1.0f - p;
	for (int i = 0; i < 4; i++) bgRGBA[i] = q * bgRGBA[i] + p * ontopRGBA[i];
	return rgba(bgRGBA);
}

std::string rgba32tohex(uint32_t x) {
	std::string res = "xxxxxxxx";
	for (int i = 7; i >= 0; i--) {
		uint32_t unit = x & 15;
		res[i] = (unit >= 10) ? ('A' + (unit - 10)) : ('0' + unit);
		x>>=4;
	}
	return res;
}

uint32_t scaleColor(uint32_t color, float f) {
	if (f < 0.0f) f = 0.0f;
	if (f > 1.0f) f = 1.0f;
	uint32_t r = (color>>24)&255;
	uint32_t g = (color>>16)&255;
	uint32_t b = (color>>8)&255;
	uint32_t a = color & 255;
	return ((uint32_t(r * f))<<24) | ((uint32_t(g * f))<<16) | ((uint32_t(b * f))<<8) | a;
}

// structs

typedef std::pair<int16_t, int16_t> Maze3dCell;

std::string to_string(Maze3dCell cell) {
	return "(" + std::to_string(cell.first) + ", " + std::to_string(cell.second) + ")";
}

struct Maze3dVec2 {
	float x = 0;
	float y = 0;

	std::string to_string() {
		return "(" + std::to_string(x) + ", " + std::to_string(y) + ")";
	}

	Maze3dVec2 operator+(const Maze3dVec2& o) {
		return {x + o.x, y + o.y};
	}
	Maze3dVec2 operator-(const Maze3dVec2& o) {
		return {x - o.x, y - o.y};
	}
	Maze3dVec2 operator*(float f) {
		return {x * f, y * f};
	}

	bool operator<(const Maze3dVec2& o) const {
		if (!isFloatZero(x - o.x)) return x < o.x;
		return y < o.y;
	}

	bool operator==(const Maze3dVec2& o) const {
		return isFloatZero(x - o.x) && isFloatZero(y - o.y);
	}

	float normsquared() {
		return x * x + y * y;
	}
	float length() {
		return sqrtf(normsquared());
	}
	float angle() {
		return normalizeAngle(atan2(y, x));
	}
	float dot(Maze3dVec2 o) {
		return x * o.x + y * o.y;
	}
	Maze3dVec2 normalized() {
		float len = length();
		if (isFloatZero(len)) return {x, y};
		float inv = 1.0f / len;
		return {x * inv, y * inv};
	}
};

Maze3dCell vec2ToCell(Maze3dVec2 v) {
	return {v.x, v.y};
}

Maze3dVec2 cellToVec2(Maze3dCell x) {
	return Maze3dVec2{float(x.first), float(x.second)};
}

// Takes an input and a unit vector, find out how much is needed to move to hit the next horizontal or vertical grid line
float raymarch(Maze3dVec2 v, Maze3dVec2 u = {1.0f, 0.0f}) {
	float remx = v.x - floorf(v.x);
	float remy = v.y - floorf(v.y);
	if (u.x > 0) remx = 1.0f - remx;
	else if (isFloatZero(remx)) remx = 1.0f;
	if (u.y > 0) remy = 1.0f - remy;
	else if (isFloatZero(remy)) remy = 1.0f;

	float relx = 1.0f;
	float rely = 1.0f;
	if (!isFloatZero(u.x)) relx = remx / fabs(u.x);
	if (!isFloatZero(u.y)) rely = remy / fabs(u.y);
	return std::min(relx, rely);
}

#endif