// Unit tests for AngleUtils.h. Run them with run_tests.bat
#include "../AngleUtils.h"
#include <cmath>
#include <iostream>

int failures = 0;

// Compare result to expected answer. remember dont use == with floats, use a tolerance instead.
void CheckClose(const char* name, float actual, float expected)
{
	if (std::fabs(actual - expected) < 0.0001f)
	{
		std::cout << "PASS  " << name << "\n";
	}
	else
	{
		std::cout << "FAIL  " << name << ": expected " << expected << " but got " << actual << "\n";
		failures++;
	}
}

int main()
{
	// WrapAngle
	CheckClose("small angle is left alone", WrapAngle(1.0f), 1.0f);
	CheckClose("a full turn wraps to zero", WrapAngle(6.2831853f), 0.0f);
	CheckClose("a full negative turn wraps to zero", WrapAngle(-6.2831853f), 0.0f);
	CheckClose("past a half turn wraps to negative", WrapAngle(4.0f), -2.2831853f);

	// TurnTowards
	CheckClose("turns by one step", TurnTowards(0.0f, 1.0f, 0.1f), 0.1f);
	CheckClose("turns the other way", TurnTowards(1.0f, 0.0f, 0.1f), 0.9f);
	CheckClose("never overshoots", TurnTowards(0.0f, 0.05f, 0.1f), 0.05f);
	CheckClose("stays put on target", TurnTowards(2.0f, 2.0f, 0.1f), 2.0f);
	CheckClose("takes the shortest path", TurnTowards(0.1f, 6.2f, 0.05f), 0.05f);

	std::cout << "\n" << failures << " test(s) failed\n";
	return failures; // 0 == success, non-zero == failure
}