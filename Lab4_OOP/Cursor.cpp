#include "Cursor.h"
#include <iostream>
#include <sstream>
#include <limits>

using namespace std;

// Конструктор за замовчуванням
Cursor::Cursor() {
	init(1, 1, horizontal, 5);
	cout << "Викликано конструктор за замовчуванням\n";
}

// Конструктор з координатами, вид і розмір стандартні
Cursor::Cursor(int startX, int startY) {
	init(startX, startY, horizontal, 5);
	cout << "Викликано конструктор з координатами\n";
}

// Конструктор з усіма параметрами
Cursor::Cursor(int startX, int startY, CursorShape startShape, int startSize) {
	init(startX, startY, startShape, startSize);
	cout << "Викликано конструктор з усіма параметрами\n";
}

// Конструктор копіювання
Cursor::Cursor(const Cursor& other)
	: x(other.x), y(other.y), shape(other.shape), size(other.size), status(other.status) {
	cout << "Викликано конструктор копіювання\n";
}

// Деструктор
Cursor::~Cursor() {
	cout << "Викликано деструктор для курсора (" << x << ", " << y << ")\n";
}

void Cursor::init(int startX, int startY, CursorShape startShape, int startSize) {
	// Перевірка значення х && y вони повинні бути більше нуля
	if (startX >= 1) {
		x = startX;
	}
	else {
		cout << "Значення X повинно бути більше за нуль\n";
		cout << "Тому значення X буде 1\n";
		x = 1;
	}
	if (startY >= 1) {
		y = startY;
	}
	else {
		cout << "Значення Y повинно бути більше за нуль\n";
		cout << "Тому значення Y буде 1\n";
		y = 1;
	}
	shape = startShape;
	// перевірка щоб розмір був від 1 до 15
	if (startSize >= 1 && startSize <= 15) {
		size = startSize;
	}
	else {
		size = 5; // Якщо користувач вів не правильно дані то ставимо стандартні 5
	}
	status = true;
}

// Зчитування цілого числа з перевіркою
static int readInt() {
	int value;
	while (!(cin >> value)) {
		if (cin.eof()) return 0; // введення закінчилося
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Помилка: введіть ціле число:\n";
	}
	return value;
}

void Cursor::Read() {
	int tempX, tempY, tempShape, tempSize; //Створюємо нові зміні куди користувач буде додавати свої дані
	cout << "Введіть нове значення кординату X( значення більше 0):\n";
	tempX = readInt();
	cout << "Введіть нове значення кординату Y ( значення більше 0):\n";
	tempY = readInt();
	cout << "Виберіть вид курсору ( 0 - горизонтальний, 1- вертикальний):\n";
	tempShape = readInt();
	// З цифри переводимо в строку для передачі даних
	CursorShape convertedShape;
	if (tempShape == 1) {
		convertedShape = vertical;
	}
	else {
		convertedShape = horizontal;
	}
	cout << "Введіть розмір курсору (від 1 до 15):\n";
	tempSize = readInt();
	init(tempX, tempY, convertedShape, tempSize); // Введення та перевірка даних
}

string Cursor::toString() const {
	stringstream ss; //Створення об'єкта ss де зручно можна об'єднати дані для подальшого виводу
	ss << "Cursor [ X: " << x
		<< ", Y: " << y
		<< " Вид курсору: " << (shape == horizontal ? " Horizontal " : " Vertical ") // Використання умови якщо то ... інакше
		<< "Розмір: " << size
		<< " Статус курсора: " << (status == true ? " Видимий" : " Прихований") << "]";
	return ss.str();
}

void Cursor::Display() const {
	cout << toString() << endl;
}
// Метод зміни координат курсору
void Cursor::SetCordinates(int newX, int newY) {
	if (newX > 0) x = newX;
	if (newY > 0) y = newY;
}

//метод зміни виду курсору
void Cursor::ChangeShape(CursorShape newShape) {
	shape = newShape;
}
// Метод зміни розміру курсору
void Cursor::SetSize(int newSize) {
	if (newSize >= 1 && newSize <= 15) {
		size = newSize;
	}
	else {
		cout << "Помилка: розмір має бути від 1 до 15" << endl;
	}
}

void Cursor::Hide() {
	status = false;
	cout << "Курсор згас" << endl;
}

void Cursor::Restoration() {
	status = true;
	cout << "Курсор з'явився" << endl;
}

// Курсори рівні, якщо всі їхні поля однакові
bool Cursor::operator==(const Cursor& other) const {
	return x == other.x && y == other.y && shape == other.shape
		&& size == other.size && status == other.status;
}

// Префіксний ++: спочатку збільшує розмір, потім повертає об'єкт
Cursor& Cursor::operator++() {
	if (size < 15) size++;
	return *this;
}

// Постфіксний ++: повертає стару копію, а розмір збільшує
Cursor Cursor::operator++(int) {
	Cursor old(*this);
	++(*this);
	return old;
}

// Префіксний --: зменшує розмір, але не менше 1
Cursor& Cursor::operator--() {
	if (size > 1) size--;
	return *this;
}

// Постфіксний --
Cursor Cursor::operator--(int) {
	Cursor old(*this);
	--(*this);
	return old;
}

// Вивід курсора через cout <<
ostream& operator<<(ostream& out, const Cursor& c) {
	out << c.toString();
	return out;
}