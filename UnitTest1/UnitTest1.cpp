#include "pch.h"
#include "CppUnitTest.h"
#include <stdexcept>
#include "../lab4.3/Array.h"
#include "../lab4.3/Decimal.h"
#include "../lab4.3/BitString.h"
#include "../lab4.3/Array.cpp"
#include "../lab4.3/Decimal.cpp"
#include "../lab4.3/BitString.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace ProjectUnitTests
{

    TEST_CLASS(ArrayTests)
    {
    public:
        TEST_METHOD(InitializationAndSize)
        {
            Array arr(5, 7);
            Assert::AreEqual(5, arr.getSize());
            Assert::AreEqual((unsigned char)7, arr[0]);
            Assert::AreEqual((unsigned char)7, arr[4]);
        }

        TEST_METHOD(IndexOutOfRangeThrowsException)
        {
            Array arr(3, 1);

            auto func = [&] { arr[3]; };
            Assert::ExpectException<std::out_of_range>(func);

            auto func_neg = [&] { arr[-1]; };
            Assert::ExpectException<std::out_of_range>(func_neg);
        }

        TEST_METHOD(BaseAddMethod)
        {
            Array a1(3, 2);
            Array a2(2, 3);
            Array* res = a1.add(a2);

            Assert::AreEqual(3, res->getSize());
            Assert::AreEqual((unsigned char)5, (*res)[0]); // 2 + 3
            Assert::AreEqual((unsigned char)5, (*res)[1]); // 2 + 3
            Assert::AreEqual((unsigned char)2, (*res)[2]); // 2 + 0

            delete res;
        }
    };

    // ==========================================
    // ТЕСТИ ДЛЯ КЛАСУ: Decimal
    // ==========================================
    TEST_CLASS(DecimalTests)
    {
    public:
        TEST_METHOD(InitializationModulo)
        {
            // УМОВА: ініціалізатор повинен братися по модулю 10
            Decimal dec(3, 15);
            Assert::AreEqual((unsigned char)5, dec[0]);
        }

        TEST_METHOD(LongArithmeticAdditionWithCarry)
        {
            Decimal d1(2, 9); // 99
            Decimal d2(1, 1); // 1

            // 99 + 1 = 100
            Array* res = d1.add(d2);
            Decimal* dRes = dynamic_cast<Decimal*>(res);

            Assert::IsNotNull(dRes);
            Assert::AreEqual(3, dRes->getSize());
            Assert::AreEqual((unsigned char)0, (*dRes)[0]); // одиниці
            Assert::AreEqual((unsigned char)0, (*dRes)[1]); // десятки
            Assert::AreEqual((unsigned char)1, (*dRes)[2]); // сотні

            delete res;
        }

        TEST_METHOD(OperatorEquals)
        {
            Decimal d1(3, 5);
            Decimal d2(3, 5);
            Decimal d3(3, 6);
            Decimal d4(4, 5);

            Assert::IsTrue(d1 == d2);
            Assert::IsFalse(d1 == d3);
            Assert::IsFalse(d1 == d4);
        }

        TEST_METHOD(AddIncompatibleTypeThrowsException)
        {
            Decimal dec(2, 5);
            BitString bit(2, 1);

            // Перевіряємо, що не можна додати BitString до Decimal через віртуальну функцію
            auto func = [&] { dec.add(bit); };
            Assert::ExpectException<std::invalid_argument>(func);
        }
    };

    // ==========================================
    // ТЕСТИ ДЛЯ КЛАСУ: BitString
    // ==========================================
    TEST_CLASS(BitStringTests)
    {
    public:
        TEST_METHOD(InitializationBinary)
        {
            // УМОВА: ініціалізатор повинен бути тільки 0 або 1
            BitString b1(3, 5);  // Має стати 111
            BitString b2(3, 0);  // Має стати 000

            Assert::AreEqual((unsigned char)1, b1[0]);
            Assert::AreEqual((unsigned char)0, b2[0]);
        }

        TEST_METHOD(BitwiseXor)
        {
            BitString b1(3, 1); // 111
            BitString b2(3, 0); // 000
            b2[1] = 1;          // b2 стає 010 (індекси: [0]=0, [1]=1, [2]=0)

            BitString res = b1 ^ b2; // 111 ^ 010 = 101

            Assert::AreEqual((unsigned char)1, res[0]);
            Assert::AreEqual((unsigned char)0, res[1]);
            Assert::AreEqual((unsigned char)1, res[2]);
        }

        TEST_METHOD(ShiftLeft)
        {
            BitString b(2, 1); // 11
            BitString shifted = b << 3; // Зсув на 3 вліво -> 11000

            Assert::AreEqual(5, shifted.getSize());
            Assert::AreEqual((unsigned char)0, shifted[0]);
            Assert::AreEqual((unsigned char)0, shifted[1]);
            Assert::AreEqual((unsigned char)0, shifted[2]);
            Assert::AreEqual((unsigned char)1, shifted[3]);
            Assert::AreEqual((unsigned char)1, shifted[4]);
        }

        TEST_METHOD(ShiftRight)
        {
            BitString b(4, 0);
            b[1] = 1; b[3] = 1; // 1010

            BitString shifted = b >> 2; // Зсув на 2 вправо -> 10 (відкинули молодші)

            Assert::AreEqual(2, shifted.getSize());
            Assert::AreEqual((unsigned char)0, shifted[0]); // колишній b[2], який був 0
            Assert::AreEqual((unsigned char)1, shifted[1]); // колишній b[3], який був 1
        }

        TEST_METHOD(BinaryAdditionWithCarry)
        {
            BitString b1(3, 1); // 111
            BitString b2(1, 1); // 1

            // 111 + 1 = 1000 (розмір має стати 4)
            Array* res = b1.add(b2);

            Assert::AreEqual(4, res->getSize());
            Assert::AreEqual((unsigned char)0, (*res)[0]);
            Assert::AreEqual((unsigned char)0, (*res)[1]);
            Assert::AreEqual((unsigned char)0, (*res)[2]);
            Assert::AreEqual((unsigned char)1, (*res)[3]);

            delete res;
        }
    };
}