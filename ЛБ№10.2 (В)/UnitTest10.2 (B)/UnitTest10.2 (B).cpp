#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest102B
{
	TEST_CLASS(UnitTest102B)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
#include <iostream>
#include <cassert>
#include "../pchLib/pch.h"

            using namespace std;

            // допоміжна функція
            Assert(cond, const string & msg) {
                if (!cond) {
                    cout << "❌ TEST FAILED: " << msg << endl;
                    exit(1);
                }
                cout << "✔ " << msg << endl;
            }

            int main() {
                cout << "Running naive unit tests...\n\n";

                // =============================
                // TEST 1: Third() for KN
                // =============================
                {
                    Student s;
                    s.spec = KN;
                    s.prog = 90;
                    Assert(Third(s) == 90, "Third() returns programming grade for KN");
                }

                // =============================
                // TEST 2: Third() for INF
                // =============================
                {
                    Student s;
                    s.spec = INF;
                    s.chm = 77;
                    Assert(Third(s) == 77, "Third() returns numerical methods grade for INF");
                }

                // =============================
                // TEST 3: Third() for ME/FI/TN
                // =============================
                {
                    Student s;
                    s.spec = FI;
                    s.ped = 66;
                    Assert(Third(s) == 66, "Third() returns pedagogy grade for FI");
                }

                // =============================
                // TEST 4: Avg()
                // =============================
                {
                    Student s;
                    s.fiz = 90;
                    s.mat = 80;
                    s.spec = KN;
                    s.prog = 70;
                    Assert(Avg(s) == (90 + 80 + 70) / 3.0, "Avg() calculates correctly");
                }

                // =============================
                // TEST 5: Greater() first key (avg)
                // =============================
                {
                    Student a, b;

                    a.spec = b.spec = KN;
                    a.fiz = a.mat = a.prog = 100;
                    b.fiz = b.mat = b.prog = 10;

                    Assert(Greater(a, b) == true, "Greater(): avg key works");
                }

                // =============================
                // TEST 6: Greater() second key (third grade)
                // =============================
                {
                    Student a, b;

                    a.spec = b.spec = KN;
                    a.fiz = b.fiz = 80;
                    a.mat = b.mat = 80;

                    a.prog = 90;   // higher third
                    b.prog = 50;

                    Assert(Greater(a, b) == true,
                        "Greater(): third key works for equal avg");
                }

                // =============================
                // TEST 7: Greater() third key (surname)
                // =============================
                {
                    Student a, b;

                    a.spec = b.spec = KN;
                    a.fiz = b.fiz = 80;
                    a.mat = b.mat = 80;
                    a.prog = b.prog = 80;

                    a.prizv = "Якимчук";
                    b.prizv = "Андрух";

                    Assert(Greater(a, b) == true,
                        "Greater(): surname descending works");
                }

                cout << "\nALL TESTS PASSED SUCCESSFULLY ✔✔✔\n";



                Assert::AreEqual(0, 0);
            }
		}
	};
}
