#include <iostream>
#include <cstring>
#include <cmath>
using namespace std;

class BigInt {
private:
    static const int MAX_DIGITS = 1000;
    int digits[MAX_DIGITS];
    int length;
    bool is_negative;
    void remove_leading_zeros();
public:
    BigInt();
    BigInt(long long num);
    BigInt(const char* str);
    BigInt operator-() const;
    BigInt& operator=(const BigInt& other);
    BigInt operator-(const BigInt& other) const;
    BigInt operator+(const BigInt& other) const;
    BigInt operator*(const BigInt& other) const;
    BigInt operator/(const BigInt& other) const;
    bool is_zero() const;
    friend ostream& operator<<(ostream& os, const BigInt& num);
    friend istream& operator>>(istream& os, const BigInt& num);
};
void BigInt::remove_leading_zeros() {                //Удаление нулей перед числом, если через конструктор со строкой ввели "0"
    while (length > 1 && digits[length - 1] == 0) {
        length--;
    }
    if (length == 1 && digits[0] == 0) {
        is_negative = false;
    }
}
BigInt::BigInt() : length(1), is_negative(false) {   //Конструктор по умолчанию
    digits[0] = 0;
}
BigInt::BigInt(long long num) {                      //Конструктор для чисел
    is_negative = num < 0;
    num = abs(num);
    length = 0;
    if (num == 0) {
        digits[0] = 0;
        length = 1;
    }
    else {
        while (num > 0 && length < MAX_DIGITS) {
            digits[length++] = num % 10;
            num /= 10;
        }
    }
}
BigInt::BigInt(const char* str) {                    //Конструктор для чисел, представленных в виде строки
    int len = strlen(str);
    int start = 0;
    is_negative = false;
    if (str[0] == '-') {
        is_negative = true;
        start = 1;
    }
    length = 0;
    for (int i = len - 1; i >= start && length < MAX_DIGITS; i--) {
        if (str[i] >= '0' && str[i] <= '9') {
            digits[length++] = str[i] - '0';
        }
    }
    remove_leading_zeros();
}
BigInt BigInt::operator-() const {
    BigInt result = *this;
    if (!result.is_zero()) {
        result.is_negative = !result.is_negative;
    }
    return result;
}
BigInt& BigInt::operator=(const BigInt& other) {    //Оператор присваивания 
    if (this != &other) {
        length = other.length;
        is_negative = other.is_negative;
        for (int i = 0; i < length; i++) {
            digits[i] = other.digits[i];
        }
    }
    return *this;
}
BigInt BigInt::operator-(const BigInt& other) const {  //Оператор разности
    //Если знаки разные
    if (is_negative != other.is_negative) {
        return *this + (-other);           //a - (-b) = a + b
    }
    // Знаки одинаковые - определяем какое число больше
    bool this_is_larger = true;
    if (length != other.length) {
        this_is_larger = (length > other.length);
    }
    else { // При равной длине сравниваем цифры от старших к младшим
        for (int i = length - 1; i >= 0; i--) {
            if (digits[i] != other.digits[i]) {
                this_is_larger = (digits[i] > other.digits[i]);
                break;
            }
        }
    }
    if (!this_is_larger) {
        return -(other - *this); 
    }
    //Вычитаем модули
    BigInt result;
    result.length = 0;
    result.is_negative = is_negative;
    int borrow = 0; // Заём из старшего разряда
    for (int i = 0; i < length; i++) {
        int diff = digits[i] - borrow; // Вычитаем заём
        if (i < other.length) {
            diff -= other.digits[i]; // Вычитаем цифру второго числа
        }
        if (diff < 0) {
            diff += 10; // Занимаем из старшего разряда
            borrow = 1;  // Устанавливаем заём для следующего разряда
        }
        else {
            borrow = 0;
        }
        result.digits[result.length++] = diff;
    }
    result.remove_leading_zeros();
    return result;
}
BigInt BigInt::operator+(const BigInt& other) const { //Оператор сложения
    //Если слагаемые разных знаков
    if (is_negative != other.is_negative) {
        if (is_negative) {
            return other - (-(*this)); // (-a) + b = b - a
        }
        else {
            return *this - (-other);  // a + (-b) = a - b
        }
    }
    //Если одинаковых знаков (складываем модули)
    BigInt result;
    result.length = 0;
    result.is_negative = is_negative;
    int carry = 0;   // Перенос из младшего разряда
    int max_length = (length > other.length) ? length : other.length;
    for (int i = 0; i < max_length || carry; i++) {
        if (result.length >= MAX_DIGITS) 
            break;
        int sum = carry;
        if (i < length) 
            sum += digits[i];
        if (i < other.length) 
            sum += other.digits[i];
        result.digits[result.length++] = sum % 10;
        carry = sum / 10;
    }
    result.remove_leading_zeros();
    return result;
}
BigInt BigInt::operator*(const BigInt& other) const {
    BigInt result;
    result.is_negative = (is_negative != other.is_negative);
    // ИНИЦИАЛИЗИРУЕМ МАССИВ НУЛЯМИ
    for (int i = 0; i < MAX_DIGITS; i++) {
        result.digits[i] = 0;
    }
    result.length = 0; // Будем увеличивать по мере вычислений
    for (int i = 0; i < length; i++) {
        int carry = 0;
        for (int j = 0; j < other.length; j++) {
            if (i + j >= MAX_DIGITS)
                break;

            int product = result.digits[i + j] + digits[i] * other.digits[j] + carry;
            result.digits[i + j] = product % 10;
            carry = product / 10;

            // Обновляем длину результата
            if (i + j >= result.length) {
                result.length = i + j + 1;
            }
        }
        // Обрабатываем оставшийся перенос
        if (carry > 0 && i + other.length < MAX_DIGITS) {
            result.digits[i + other.length] += carry;
            if (i + other.length >= result.length) {
                result.length = i + other.length + 1;
            }
        }
    }
    result.remove_leading_zeros();
    return result;
}
BigInt BigInt::operator/(const BigInt& other) const {  //оператор деления
    if (other.is_zero()) {
        throw runtime_error("Деление на ноль");
    }
    if (this->is_zero()) return BigInt(0LL);
    // Абсолютные значения
    BigInt pos_this = this->is_negative ? -(*this) : *this;
    BigInt pos_other = other.is_negative ? -other : other;
    BigInt result(0LL); //частное
    BigInt temp = pos_this;  // Текущий остаток (начинаем с делимого)
    BigInt one(1LL); //константа для увеличения счетчика

    // Пока можем вычитать без получения отрицательного числа
    BigInt attempt = temp - pos_other; //делимое - делитель (проверка можно ли вообще делить)
    while (!attempt.is_negative) {
        temp = attempt;
        result = result + one;
        attempt = temp - pos_other;  // Обновляем attempt для следующей проверки
    }
    result.is_negative = (is_negative != other.is_negative);
    result.remove_leading_zeros();
    return result;
}
bool BigInt::is_zero() const {
    return (length == 1 && digits[0] == 0);
}
ostream& operator<<(ostream& os, const BigInt& num) {
    if (num.is_negative) {
        os << '-';
    }
    for (int i = num.length - 1; i >= 0; i--) {
        os << num.digits[i];
    }
    return os;
}
istream& operator>>(istream& is, BigInt& num) {
    string input;
    is >> input;
    // Проверка на корректность ввода
    if (input.empty()) {
        num = BigInt();
        return is;
    }
    // Проверяем, что строка содержит только цифры и знак
    int start = 0;
    if (input[0] == '-' || input[0] == '+') {
        start = 1;
    }
    for (size_t i = start; i < input.length(); i++) {
        if (!isdigit(input[i])) {
            // Устанавливаем флаг ошибки
            is.setstate(std::ios::failbit);
            num = BigInt();
            return is;
        }
    }
    num = BigInt(input.c_str());
    return is;
}
class BigFloat {                  //123.45 = [1,2,3,4,5] × 10² (length=5, exponent=2)
private:
    static const int MAX_DIGITS = 1000;
    int digits[MAX_DIGITS];  // Мантисса (значащие цифры)
    int length;              // Длина мантиссы
    int exponent;            // Экспонента (порядок)
    bool is_negative;        // Знак

    void remove_leading_zeros(); //удаление нулей вначале
    void remove_trailing_zeros(); //удаление нулей в конце
    void normalize();
    void align_exponents(BigFloat& other); 
public:
    BigFloat();
    BigFloat(long long num);
    BigFloat(double num);
    BigFloat(const char* str);
    BigFloat operator-() const;
    BigFloat operator+(const BigFloat& other) const;
    BigFloat operator-(const BigFloat& other) const;
    BigFloat operator*(const BigFloat& other) const;
    BigFloat operator/(const BigFloat& other) const;
    bool is_zero() const;
    friend ostream& operator<<(ostream& os, const BigFloat& num);
    friend istream& operator>>(istream& is, BigFloat& num);
};
void BigFloat::remove_leading_zeros() {
    int leading_zeros = 0;
    for (int i = 0; i < length - 1; i++) {
        if (digits[i] != 0) break;
        leading_zeros++;
    }
    if (leading_zeros > 0) {
        for (int i = 0; i < length - leading_zeros; i++) {
            digits[i] = digits[i + leading_zeros];
        }
        length -= leading_zeros;
    }
    if (length == 0) {
        digits[0] = 0;
        length = 1;
        exponent = 0;
        is_negative = false;
    }
}
void BigFloat::remove_trailing_zeros() {
    int trailing_zeros = 0;
    for (int i = length - 1; i >= 0; i--) {
        if (digits[i] != 0) 
            break;
        trailing_zeros++;
    }
    length -= trailing_zeros;
    if (length == 0) {
        digits[0] = 0;
        length = 1;
        exponent = 0;
        is_negative = false;
    }
}
void BigFloat::normalize() {
    remove_leading_zeros();
    remove_trailing_zeros();
    int shift = 0;
    for (int i = 0; i < length; i++) {
        if (digits[i] != 0) {
            shift = i;
            break;
        }
    }
    if (shift > 0) {
        for (int i = 0; i < length - shift; i++) {
            digits[i] = digits[i + shift];
        }
        length -= shift;
        exponent -= shift;
    }
}
void BigFloat::align_exponents(BigFloat& other) {        // Выравниваем экспоненты для сложения/вычитания
    int exp_diff = exponent - other.exponent;
    if (exp_diff > 0) {
        // Сдвигаем other вправо
        if (other.length + exp_diff <= MAX_DIGITS) {
            for (int i = other.length - 1; i >= 0; i--) {
                other.digits[i + exp_diff] = other.digits[i];
            }
            for (int i = 0; i < exp_diff; i++) {
                other.digits[i] = 0;
            }
            other.length += exp_diff;
            other.exponent += exp_diff;
        }
    }
    else if (exp_diff < 0) {
        // Сдвигаем this вправо
        exp_diff = -exp_diff;
        BigFloat& self = *this;
        if (self.length + exp_diff <= MAX_DIGITS) {
            for (int i = self.length - 1; i >= 0; i--) {
                self.digits[i + exp_diff] = self.digits[i];
            }
            for (int i = 0; i < exp_diff; i++) {
                self.digits[i] = 0;
            }
            self.length += exp_diff;
            self.exponent += exp_diff;
        }
    }
}
BigFloat::BigFloat() : length(1), exponent(0), is_negative(false) {
    digits[0] = 0;
}
BigFloat::BigFloat(long long num) {
    is_negative = num < 0;
    long long abs_num = std::abs(num);
    length = 0;
    exponent = 0;
    if (abs_num == 0) {
        digits[0] = 0;
        length = 1;
    }
    else {
        // Определяем порядок числа
        long long temp = abs_num;
        int num_digits = 0;
        while (temp > 0) {
            temp /= 10;
            num_digits++;
        }
        exponent = num_digits - 1;
        temp = abs_num;
        // Записываем цифры в обратном порядке
        for (int i = 0; i < num_digits && length < MAX_DIGITS; i++) {
            digits[num_digits - 1 - i] = temp % 10;
            temp /= 10;
            length++;
        }
    }
    normalize();
}
BigFloat::BigFloat(double num) {
    // Преобразуем double в строку и используем строковый конструктор
    char buffer[100];
    snprintf(buffer, sizeof(buffer), "%.15e", num);
    *this = BigFloat(buffer);
}
BigFloat::BigFloat(const char* str) {
    // Инициализируем нулями
    for (int i = 0; i < MAX_DIGITS; i++) {
        digits[i] = 0;
    }
    length = 0;
    exponent = 0;
    is_negative = false;
    int len = strlen(str);
    int start = 0;
    // Обрабатываем знак
    if (str[0] == '-') {
        is_negative = true;
        start = 1;
    }
    else if (str[0] == '+') {
        start = 1;
    }
    // Ищем десятичную точку и экспоненту
    int dot_pos = -1;
    int e_pos = -1;
    for (int i = start; i < len; i++) {
        if (str[i] == '.') dot_pos = i;
        if (str[i] == 'e' || str[i] == 'E') e_pos = i;
    }
    if (e_pos == -1) e_pos = len;
    // Обрабатываем мантиссу
    int mantissa_start = start;
    int mantissa_end = e_pos;
    // Считаем цифры до и после точки
    int digits_before_dot = 0;
    int digits_after_dot = 0;
    if (dot_pos == -1) {
        // Нет точки - все цифры до экспоненты
        digits_before_dot = e_pos - start;
    }
    else {
        digits_before_dot = dot_pos - start;
        digits_after_dot = e_pos - dot_pos - 1;
    }
    exponent = digits_before_dot - 1;
    // Записываем цифры мантиссы
    int write_pos = 0;
    for (int i = start; i < e_pos; i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            if (write_pos < MAX_DIGITS) {
                digits[write_pos++] = str[i] - '0';
                length++;
            }
        }
    }
    // Обрабатываем экспоненту если есть
    if (e_pos < len - 1) {
        int exp_value = 0;
        bool exp_negative = false;
        if (str[e_pos + 1] == '-') {
            exp_negative = true;
            start = e_pos + 2;
        }
        else if (str[e_pos + 1] == '+') {
            start = e_pos + 2;
        }
        else {
            start = e_pos + 1;
        }
        for (int i = start; i < len; i++) {
            if (str[i] >= '0' && str[i] <= '9') {
                exp_value = exp_value * 10 + (str[i] - '0');
            }
        }
        if (exp_negative) {
            exponent -= exp_value;
        }
        else {
            exponent += exp_value;
        }
    }
    normalize();
}
BigFloat BigFloat::operator-() const {
    BigFloat result = *this;
    if (!result.is_zero()) {
        result.is_negative = !result.is_negative;
    }
    return result;
}
BigFloat BigFloat::operator+(const BigFloat& other) const {
    if (is_negative != other.is_negative) {
        if (is_negative) {
            return other - (-(*this));
        }
        else {
            return *this - (-other);
        }
    }
    BigFloat a = *this;
    BigFloat b = other;
    a.align_exponents(b);
    BigFloat result;
    result.is_negative = is_negative;
    result.exponent = a.exponent;
    result.length = 0;
    int carry = 0;
    int max_length = (a.length > b.length) ? a.length : b.length;
    for (int i = 0; i < max_length || carry; i++) {
        if (result.length >= MAX_DIGITS) 
            break;
        int sum = carry;
        if (i < a.length) 
            sum += a.digits[i];
        if (i < b.length) 
            sum += b.digits[i];
        result.digits[result.length++] = sum % 10;
        carry = sum / 10;
    }
    result.normalize();
    return result;
}
BigFloat BigFloat::operator-(const BigFloat& other) const {
    if (is_negative != other.is_negative) {
        return *this + (-other);
    }
    BigFloat a = *this;
    BigFloat b = other;
    a.align_exponents(b);
    // Определяем какое число больше
    bool a_is_larger = true;
    if (a.length != b.length) {
        a_is_larger = (a.length > b.length);
    }
    else {
        for (int i = a.length - 1; i >= 0; i--) {
            if (a.digits[i] != b.digits[i]) {
                a_is_larger = (a.digits[i] > b.digits[i]);
                break;
            }
        }
    }
    if (!a_is_larger) {
        BigFloat result = b - a;
        result.is_negative = !result.is_negative;
        return result;
    }
    BigFloat result;
    result.is_negative = is_negative;
    result.exponent = a.exponent;
    result.length = 0;
    int borrow = 0;
    for (int i = 0; i < a.length; i++) {
        int diff = a.digits[i] - borrow;
        if (i < b.length) {
            diff -= b.digits[i];
        }
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        }
        else {
            borrow = 0;
        }
        result.digits[result.length++] = diff;
    }
    result.normalize();
    return result;
}
BigFloat BigFloat::operator*(const BigFloat& other) const {
    BigFloat result;
    result.is_negative = (is_negative != other.is_negative);
    result.exponent = exponent + other.exponent;
    result.length = 0;
    int temp[MAX_DIGITS] = { 0 };
    for (int i = 0; i < length; i++) {
        int carry = 0;
        for (int j = 0; j < other.length; j++) {
            if (i + j >= MAX_DIGITS) break;

            int product = temp[i + j] + digits[i] * other.digits[j] + carry;
            temp[i + j] = product % 10;
            carry = product / 10;
        }
        if (carry > 0 && i + other.length < MAX_DIGITS) {
            temp[i + other.length] += carry;
        }
    }
    result.length = length + other.length;
    if (result.length > MAX_DIGITS) {
        result.length = MAX_DIGITS;
    }
    for (int i = 0; i < result.length; i++) {
        result.digits[i] = temp[i];
    }
    result.normalize();
    return result;
}
BigFloat BigFloat::operator/(const BigFloat& other) const {
    if (other.is_zero()) {
        throw runtime_error("Деление на ноль");
    }
    if (this->is_zero()) 
        return BigFloat(0LL);
    BigFloat a = *this;
    BigFloat b = other;
    // Нормализуем чтобы a < b * 10
    while (true) {
        BigFloat test = a - b;
        if (test.is_negative) 
            break;
        BigFloat temp = b;
        int scale = 0;
        while (!(a - temp).is_negative) {
            temp = temp * BigFloat(10LL);
            scale++;
        }
        break;
    }
    BigFloat result(0LL);
    BigFloat temp = a.is_negative ? -a : a;
    BigFloat divisor = b.is_negative ? -b : b;
    BigFloat one(1LL);

    BigFloat attempt = temp - divisor;
    while (!attempt.is_negative) {
        temp = attempt;
        result = result + one;
        attempt = temp - divisor;
    }
    result.is_negative = (is_negative != other.is_negative);
    result.normalize();
    return result;
}
bool BigFloat::is_zero() const {
    for (int i = 0; i < length; i++) {
        if (digits[i] != 0) return false;
    }
    return true;
}
ostream& operator<<(ostream& os, const BigFloat& num) {
    os << num.to_string();
    return os;
}
istream& operator>>(istream& is, BigFloat& num) {
    string input;
    is >> input;
    num = BigFloat(input.c_str());
    return is;
}
int main() {
    BigInt a(1234567891);
    BigInt b("-987654320");
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a * b = " << a * b << endl;
    cout << "a / b = " << a / b <<"\n" << endl;

    BigFloat f1(1234567891.123);
    BigFloat f2("-987654320.284");
    cout << "f1 = " << f1 << endl;
    cout << "f2 = " << f2 << endl;
    cout << "f1 + f2 = " << f1 + f2 << endl;
    cout << "f1 * f2 = " << f1 * f2 << endl;
    cout << "f1 / f2 = " << f1 / f2 << endl;
}