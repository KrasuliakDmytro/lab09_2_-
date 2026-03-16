#include "pch.h"
#include "CppUnitTest.h"
#include "../lr09_2_A/lr09_2_A.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestGetAverage)
		{
			Student s;

			s.physics = 90;
			s.math = 90;
			s.informatics = 90;

			double avg = GetAverage(s);

			Assert::AreEqual(90.0, avg);
		}

		TEST_METHOD(TestBuildIndexArray)
		{
			Student s[3];

			s[0] = { "Петренко",1,INFORMATICS,70,70,70 }; // avg = 70
			s[1] = { "Іваненко",2,INFORMATICS,90,90,90 }; // avg = 90
			s[2] = { "Шевченко",3,INFORMATICS,80,80,80 }; // avg = 80

			int index[3];

			BuildIndexArray(s, 3, index);

			Assert::AreEqual(0, index[0]); // найменший avg
			Assert::AreEqual(2, index[1]);
			Assert::AreEqual(1, index[2]);
		}

		TEST_METHOD(TestBinarySearchFound)
		{
			Student s[3];

			s[0] = { "Петренко",1,INFORMATICS,70,70,70 };
			s[1] = { "Іваненко",2,INFORMATICS,80,80,80 };
			s[2] = { "Шевченко",3,INFORMATICS,90,90,90 };

			int index[3];

			BuildIndexArray(s, 3, index);

			int result = BinarySearch(s, index, 3, "Іваненко", 2, 80.0);

			Assert::AreEqual(1, result);
		}

		TEST_METHOD(TestBinarySearchNotFound)
		{
			Student s[3];

			s[0] = { "Петренко",1,INFORMATICS,70,70,70 };
			s[1] = { "Іваненко",2,INFORMATICS,80,80,80 };
			s[2] = { "Шевченко",3,INFORMATICS,90,90,90 };

			int index[3];

			BuildIndexArray(s, 3, index);

			int result = BinarySearch(s, index, 3, "Бойко", 1, 75.0);

			Assert::AreEqual(-1, result);
		}
	};
}
