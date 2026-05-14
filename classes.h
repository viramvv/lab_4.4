#ifndef CLASSES_H
#define CLASSES_H

#include <iostream>
#include <string>
#include <typeinfo>
#include <cmath>
#include <iomanip>


class Pair {
public:
    // Згідно з умовою: всі спільні поля описані в абстрактному класі
    double first;
    double second;

    // Конструктор базового класу для ініціалізації спільних полів
    Pair(double f = 0, double s = 0) : first(f), second(s) {}

    // Віртуальний деструктор: гарантує коректне видалення об'єктів 
    // похідних класів через вказівник на базовий клас.
    virtual ~Pair() {}

    // ЧИСТІ ВІРТУАЛЬНІ ФУНКЦІЇ (Pure Virtual Functions)
    // Символ "= 0" робить клас абстрактним. Нащадки зобов'язані їх реалізувати.
    virtual Pair* add(const Pair* other) const = 0; // Додавання
    virtual Pair* sub(const Pair* other) const = 0; // Віднімання
    
    // Функції вводу/виводу, які мають бути перевизначені
    virtual void print() const = 0; 
    virtual void input() = 0;
};


class Money : public Pair {
public:
    // Поля успадковані: first (гривні), second (копійки)
    Money(long grn = 0, unsigned char kop = 0) : Pair((double)grn, (double)kop) {}

    // Реалізація вводу: перетворюємо введений тип у double для зберігання в Pair
    void input() override {
        long g; int k;
        std::cout << "Введіть гривні: "; std::cin >> g;
        std::cout << "Введіть копійки: "; std::cin >> k;
        first = (double)g;
        second = (double)(unsigned char)k;
    }

    // Реалізація виводу: формат "Гривні,Копійки"
    void print() const override {
        // setfill('0') та setw(2) додають "0" перед копійками, якщо їх < 10 (наприклад, 1,05)
        std::cout << (long)first << "," << std::setfill('0') << std::setw(2) << (int)(unsigned char)second << " UAH";
    }

    // Реалізація додавання через вказівники
    Pair* add(const Pair* other) const override {
        // Перераховуємо все в копійки для точності
        long total_kop = ((long)first * 100 + (long)second) +
                         ((long)other->first * 100 + (long)other->second);
        // Створюємо новий динамічний об'єкт Money
        return new Money(total_kop / 100, (unsigned char)(total_kop % 100));
    }

    Pair* sub(const Pair* other) const override {
        long total_kop = ((long)first * 100 + (long)second) -
                         ((long)other->first * 100 + (long)other->second);
        return new Money(total_kop / 100, (unsigned char)std::abs(total_kop % 100));
    }

    // Специфічний метод для Money (ділення на число)
    Pair* divideByScalar(double factor) const {
        if (factor == 0) return new Money(0, 0);
        long total_kop = std::round(((long)first * 100 + (long)second) / factor);
        return new Money(total_kop / 100, (unsigned char)(total_kop % 100));
    }
};


class Complex : public Pair {
public:
    // Поля успадковані: first (дійсна частина a), second (уявна частина b)
    Complex(double re = 0, double im = 0) : Pair(re, im) {}

    void input() override {
        std::cout << "Дійсна частина (a): "; std::cin >> first;
        std::cout << "Уявна частина (b): "; std::cin >> second;
    }

    void print() const override {
        // Формат виводу: (a + bi)
        std::cout << "(" << first << (second >= 0 ? " + " : " - ") << std::abs(second) << "i)";
    }

    // Перевизначення математичних операцій за формулами з завдання
    Pair* add(const Pair* other) const override {
        return new Complex(first + other->first, second + other->second);
    }

    Pair* sub(const Pair* other) const override {
        return new Complex(first - other->first, second - other->second);
    }

    // Специфічний метод: Множення (a1*a2 - b1*b2, a1*b2 + a2*b1)
    Pair* mul(const Complex* other) const {
        return new Complex(first * other->first - second * other->second,
                           first * other->second + second * other->first);
    }

    // Специфічний метод: Спряжене число (a, -b)
    Pair* conj() const {
        return new Complex(first, -second);
    }
};


inline void showObjectInfo(const Pair& obj) {
    // typeid(obj).name() — повертає справжній тип об'єкта під час виконання (RTTI)
    std::cout << "Справжній тип: " << typeid(obj).name() << " | Значення: ";
    
    // ВІРТУАЛЬНИЙ ВИКЛИК: програма сама знайде, чий print() викликати
    obj.print();
    std::cout << std::endl;
}

#endif