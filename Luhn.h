#pragma once
#include <Siv3D.hpp>

// Luhnのアルゴリズム
void LuhnSample()
{
	Scene::SetBackground(Palette::White);

	// チェック
	auto CheckLuhn = [](int digits)
	{
		int sum = 0;
		bool isEven = false;

		for (int exp = 1; digits / exp > 0; exp *= 10)
		{
			// 数字を取り出す
			int digit = (digits / exp) % 10;

			if (isEven)
			{
				digit *= 2; // 2倍
				digit = digit > 9 ? digit - 9 : digit; // 二桁の場合は足した数は-9したもの(手計算すると分かりやすい)
			}

			sum += digit;
			isEven = !isEven; // 反転
		}

		return (sum % 10) == 0;
	};

	// 生成
	auto CreateLuhn = [](int digits)
	{
		int sum = 0;
		bool isOdd = true; // 逆にして生成

		for (int exp = 1; digits / exp > 0; exp *= 10)
		{
			// 数字を取り出す
			int digit = (digits / exp) % 10;

			if (isOdd)
			{
				digit *= 2; // 2倍
				digit = digit > 9 ? digit - 9 : digit; // 二桁の場合は足した数は-9したもの(手計算すると分かりやすい)
			}

			sum += digit;
			isOdd = !isOdd; // 反転
		}

		int checkDigit = 10 - sum % 10;

		return checkDigit == 10 ? 0 : checkDigit; // 二桁の場合は0を付与
	};

	int testDigits = 103523529;
	int checkDigit = CreateLuhn(testDigits);
	Print << U"Check Digit: " << checkDigit;

	int dummyDigits = 100523529;
	int trueDigits = testDigits * 10 + checkDigit;
	int falseDigits = dummyDigits * 10 + checkDigit;

	Print << trueDigits << U" is " << CheckLuhn(trueDigits);
	Print << falseDigits << U" is " << CheckLuhn(falseDigits);

	while (System::Update())
	{
	}
}
