#pragma once
#include <string>
#include <iostream>

// Перелік видів курсору
enum CursorShape {
	horizontal,
	vertical
};
class Cursor // Створення класу 
{
public:
	// Конструктори
	Cursor(); // за замовчуванням
	Cursor(int startX, int startY); // з координатами
	Cursor(int startX, int startY, CursorShape startShape, int startSize); // з усіма параметрами
	Cursor(const Cursor& other); // копіювання
	// Деструктор
	~Cursor();
	void init(int startX, int startY, CursorShape startShape, int startSize);
	void Read();
	void Display() const;
	std::string toString() const; // переведення в строку
	// Методи з завдання 20 варіанта
	void SetCordinates(int newX, int newY); //метод зміни кординатів
	void ChangeShape(CursorShape newShape); //метод зміни виду курсору
	void SetSize(int newSize); //Метод зміни розміру курсору
	void Hide(); // Гасіння курсору
	void Restoration(); //Відновлення курсора 

	// Перевантаження операцій
	bool operator==(const Cursor& other) const; // порівняння
	Cursor& operator++();   // префіксний ++
	Cursor operator++(int); // постфіксний ++
	Cursor& operator--();   // префіксний --
	Cursor operator--(int); // постфіксний --
	friend std::ostream& operator<<(std::ostream& out, const Cursor& c); // вивід

private:
	int x;
	int y;
	CursorShape shape;
	int size; // *Примітка розмір від 1 до 15
	bool status; // Видно чи не видно курсор
};