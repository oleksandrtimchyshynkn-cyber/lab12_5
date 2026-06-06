#include "pch.h"
#include "CppUnitTest.h"
#include "../lab12_5/lab12_5.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestPushAndCount)
        {
            Elem* top = NULL;
            Assert::AreEqual(0, countElements(top));

            push(top, 10);
            Assert::AreEqual(1, countElements(top));
            Assert::AreEqual(10, top->info);

            push(top, 20);
            Assert::AreEqual(2, countElements(top));
            Assert::AreEqual(20, top->info);

            clear(top);
        }

        TEST_METHOD(TestPop)
        {
            Elem* top = NULL;
            push(top, 15);
            push(top, 25);

            Assert::AreEqual(25, pop(top));
            Assert::AreEqual(15, pop(top));
            Assert::IsNull(top);
        }

        TEST_METHOD(TestFileProcessing)
        {
            string testFile = "test_stacks.txt";
            ofstream outFile(testFile);
            outFile << "3 100\n3 200\n7 500\n";
            outFile.close();

            Elem* stacks[MAX_STACKS] = { NULL };
            createFromFile(stacks, MAX_STACKS, testFile);

            Assert::AreEqual(2, countElements(stacks[3]));
            Assert::AreEqual(200, stacks[3]->info);
            Assert::AreEqual(100, stacks[3]->link->info);

            Assert::AreEqual(1, countElements(stacks[7]));
            Assert::AreEqual(500, stacks[7]->info);

            Assert::IsNull(stacks[0]);

            for (int i = 0; i < MAX_STACKS; i++) {
                clear(stacks[i]);
            }
            remove(testFile.c_str());
        }
    };
}