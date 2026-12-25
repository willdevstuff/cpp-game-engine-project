#pragma once
#include <cmath>
// Shared helpers for working with angles, all in radians

constexpr float PI = 3.14159265f;
constexpr float TWO_PI = 2.0f * PI;

// Wraps any angle into the range -PI to PI
inline float WrapAngle(float angle)
{
	return std::remainder(angle, TWO_PI);
}

// Turns current towards target by at most maxStep, taking the shorter way round and never overshooting
inline float TurnTowards(float current, float target, float maxStep)
{
	float difference = WrapAngle(target - current);
	if (std::fabs(difference) <= maxStep) return target;
	return WrapAngle(current + (difference > 0 ? maxStep : -maxStep));
}
