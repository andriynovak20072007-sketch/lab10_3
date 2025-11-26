#include "pch.h"
#include "CppUnitTest.h"
#include "../PR10.3/lab10_3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest103
{
	TEST_CLASS(UnitTest103)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			int day = 12;
			int month = 3;
			int year = 2010;
			bool r = IsValidDate(day, month, year);
			Assert::AreEqual(true, r);
		}
	};
}
