#include "pch.h"
#include "CppUnitTest.h"
#include "../PR06.4.it/PR06.4.it.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(Test_FindMaxElement)
		{
			double arr[] = { 10.1, 20.2, 5.5, 80.8, 30.3 };
			size_t size = 5;
			double expected_max_value = 80.8;

			double max_value = find_max_element(arr, size);

			Assert::AreEqual(expected_max_value, max_value, 0.0001,
				L"Test FindMaxElement Failed: Incorrect maximum value found.");
		}

		TEST_METHOD(Test_FindLastNegativeIndex)
		{
			double arr[] = { 10.1, -5.0, 5.5, -2.0, 30.3 };
			size_t size = 5;
			int expected_index = 3; 

			int last_neg_index = find_last_negative_index(arr, size);

			Assert::AreEqual(expected_index, last_neg_index,
				L"Test FindLastNegativeIndex Failed: Incorrect index of last negative element.");
		}

	};
}