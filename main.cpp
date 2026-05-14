#include "classes.h"

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif

    std::cout << "=== ДЕМОНСТРАЦІЯ РОБОТИ З АБСТРАКТНИМИ КЛАСАМИ ===\n\n";

    // 1. Створення поліморфних об'єктів
    Pair* m1 = new Money(120, 50);
    Pair* m2 = new Money(10, 80);
    Pair* c1 = new Complex(4, 5);
    Pair* c2 = new Complex(2, -3);

    // 2. Демонстрація віртуального виклику через функцію з посиланням
    std::cout << "Інформація про об'єкти (RTTI + Virtual Call):\n";
    showObjectInfo(*m1);
    showObjectInfo(*c1);
    std::cout << "--------------------------------------------------\n";

    // 3. Операції з Money
    std::cout << "\n[Операції з Money]\n";
    Pair* m_res = m1->add(m2);
    std::cout << "Сума грошей: "; m_res->print(); std::cout << std::endl;

    // 4. Операції з Complex
    std::cout << "\n[Операції з Complex]\n";
    Pair* c_res = c1->sub(c2);
    std::cout << "Різниця чисел: "; c_res->print(); std::cout << std::endl;

    // 5. Виклик специфічного методу через dynamic_cast
    Complex* cp1 = dynamic_cast<Complex*>(c1);
    if (cp1) {
        Pair* c_conj = cp1->conj();
        std::cout << "Спряжене число для c1: "; c_conj->print(); std::cout << std::endl;
        delete c_conj;
    }

    // Очищення пам'яті
    delete m1; delete m2; delete m_res;
    delete c1; delete c2; delete c_res;

    std::cout << "\nПрограму завершено успішно." << std::endl;
    return 0;
}