#include "pch.h"
#include "CppUnitTest.h"
#include "../gitpr10.2B/gitpr10.2B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestVariantB
{
    TEST_CLASS(UnitTestVariantB)
    {
    public:

        TEST_METHOD(TestSortStudents)
        {
            Student arr[3] = {
                {"Ivanov", 2, INF, 5, 4, {0}},
                {"Petrov", 1, CS, 4, 5, {0}},
                {"Sidorov", 2, CS, 3, 4, {0}}
            };

            SortStudents(arr, 3);

            Assert::AreEqual(string("Petrov"), arr[0].lastName);
            Assert::AreEqual(string("Sidorov"), arr[1].lastName);
            Assert::AreEqual(string("Ivanov"), arr[2].lastName);
        }

        TEST_METHOD(TestCreateIndexArray)
        {
            Student arr[2] = {
                {"Zhuk", 2, CS, 5, 5, {0}},
                {"Abram", 1, INF, 4, 3, {0}}
            };
            int idx[2];
            CreateIndexArray(arr, idx, 2);

            Assert::AreEqual(0, idx[0]);
            Assert::AreEqual(1, idx[1]);
        }

        TEST_METHOD(TestBinarySearchFound)
        {
            Student arr[2] = {
                {"Ivanov", 2, CS, 5, 5, {0}},
                {"Petrov", 1, INF, 4, 3, {0}}
            };
            SortStudents(arr, 2);

            int idx = BinarySearch(arr, 2, "Petrov", INF, 1);
            Assert::AreEqual(1, idx);
        }

        TEST_METHOD(TestBinarySearchNotFound)
        {
            Student arr[2] = {
                {"Ivanov", 2, CS, 5, 5, {0}},
                {"Petrov", 1, INF, 4, 3, {0}}
            };
            SortStudents(arr, 2);

            int idx = BinarySearch(arr, 2, "Sidorov", CS, 2);
            Assert::AreEqual(-1, idx);
        }
    };
}