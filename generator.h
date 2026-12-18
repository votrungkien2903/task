#pragma once

template <typename T>
class Generator
{
public:
    // Виртуальный деструктор базового класса генераторов.
    virtual ~Generator() = default;

    /**
     * @brief Создает и возвращает одно значение.
     * @return Сгенерированное значение типа T.
     */
    virtual T generate() const = 0;
};
