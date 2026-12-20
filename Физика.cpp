#include <iostream>
#include <string>
#include <cmath>
#include <limits>
#include <iomanip>
#include <string_view>

using namespace std;

namespace Const {
	constexpr double g = 10;
	constexpr double i = 1000000;
	constexpr double Sm2 = 10000;
	constexpr int Kpa = 1000;
	constexpr double h_m = 100;
}

//Очищение буфера.
void checkForErr() {
	cin.clear();
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
void checkforcin() {
	checkForErr();
	cerr << "Введите число!" << endl;
}

double readNumber(const string_view& s, double& x, bool allowzero = false) {
	while (true) {
		cout << s;
		if ((cin >> ws >> x) && (allowzero ? x >= 0 : x > 0)) return x;
		else {
			checkForErr();
			cerr << (allowzero ? "Введите число >= 0!\n\n" : "Введите положительное число!\n\n");
		}
	}
}


// Функция гайд
void Guide() {
	cout << "Программа работает в системе СИ\n";
	cout << "Если вам неизвестно какое-то значение то в строку ввода пишите '0' " << endl;
	cout << "Если хотите выйти введите exit или Exit.\n";
	cout << "1. Перевод кубических см в кубические метры.\n" <<
		"2. Задачи с плотностью.\n" << "3. Нахождение работы.\n" << "4. Давление (обычное и на глубине).\n" << "5. Сила Архимеда.\n" << "6. Энергия. \n";
	cout << '\n';
}
//end

//Функция переводит сантиметры кубические в кубические метры
void cm_to_metres() {
	cout << fixed << setprecision(6);
	double cm = 0;
	readNumber("Введите см для перевода в метры: ", cm, false);
	cout << '\n';
	cout << "Результат: " << cm / Const::i << "м^3" << endl << '\n';
}
//end

//Функция берет два значения у пользователя v & m & p что то одно неизвестно, функция автоматически определяет какой элемент в недостатке
void plotnost() {
	cout << fixed << setprecision(6);
	double v = 0.0;
	double p = 0;
	double m = 0.0;
	readNumber("Введите что известно в v: ", v, true);
	cout << '\n';
	readNumber("Введите плотность тела p: ", p, true);
	cout << '\n';
	readNumber("Введите массу m: ", m, true);
	cout << '\n';
	//end

		//Проверка на неверный ввод
	if (v != 0 && p != 0 && m != 0) {
		cerr << "Не может быть известно все искать тут нечего!\n";
		return;
	}
	//Первое условие
	if (v != 0 && p != 0 && m == 0) {
		cout << "Масса равна: " << v * p << "кг" << endl << '\n';
	}
	//Второе условие
	if (m != 0 && v != 0 && p == 0) {
		cout << "Плотность равна: " << m / v << " кг/м^3" << endl << '\n';
	}
	//Третье условие
	if (p != 0 && m != 0 && v == 0) {
		v = m / p;
		cout << "Объем равен: " << v << " м^3" << endl << '\n';
	}
	//Проверка вариаций ввода
	if ((v == 0 && p == 0) || (m == 0 && v == 0) || (p == 0 && m == 0)) {cerr << "Не может быть неизвестно более двух чисел! Попробуйте снова...\n\n"; return; }
}
//end

// Функция нахождения силы тяжести объекта или тела.
double Cila() {
	double m = 0.0;
	readNumber("Введите массу m: ", m, false);
	cout << '\n';
	return m * Const::g;
}
//end

//Фунция берет результат функции сила и вычисляет работу в Дж.
void Rabota() {
	cout << fixed << setprecision(2);
	double s = 0.0;
	double F = Cila();
	readNumber("Введите путь s: ", s, false);
	cout << '\n';
	cout << "Работа равна: " << F * s << " Джоулей" << endl << '\n';
}
//end

void davlenie() {
	double S = 0.0;
	int n = 0;
	double p = 0.0;
	double h = 0.0;
	cout << "Выберите тип расчёта: 1 — давление твёрдого тела, 2 — давление жидкости на глубине: " << endl;
	cout << "1. Давление" << endl << "2. Давление на глубине" << endl;
start:
	cout << "Введите значение от 1 до 2: ";
	if (!(cin >> ws >> n)) {
		checkforcin();
		return;
	}
	if (n != 1 && n != 2) {
		cerr << "Введите 1 или 2!\n";
		goto start;
		return;
	}

	if (n == 2) {
		cout << '\n';
		readNumber("Введите плотность: ", p, false);
		cout << '\n';
		readNumber("Введите высоту/глубину в см: ", h, false);
		h = h / Const::h_m;
		double davlenie = h * Const::g * p;
		cout << '\n';
		cout << "Давление равно: " << davlenie << " Па или " << davlenie / Const::Kpa << " кПа" << endl;

	}
	else if (n == 1) {
		cout << '\n';
		double F = Cila();
		readNumber("Введите площадь опоры S: ", S, false);
		S = S / Const::Sm2;
		double davlenie1 = F / S;
		cout << '\n';
		cout << "Давлениe равно: " << davlenie1 << " Па или " << (F / S) / Const::Kpa << " кПа" << endl << '\n';
		cout << fixed << setprecision(3);
	}
}

void Farh() {
	double p = 0.0;
	double V = 0.0;
	readNumber("Введите плотность жидкости p: ", p, false);
	cout << '\n';
	readNumber("Введите объем погруженного тела V: ", V, false);
	cout << fixed << setprecision(2);
	double F = p * Const::g * V;
	cout << '\n';
	cout << "Сила Архимеда равна: " << F << "H\n";
	cout << '\n';

}

void Energy() {
	double m = 0.0;
	double v = 0.0;
	int n = 0;
	double h = 0.0;
	double Ek = 0.0;
	double Ep = 0.0;

	cout << "Если выражение неизвестно то вводите '0' \n";
	cout << "Выберите тип энергии:\n1.Кинетическая\n2.Потенциальная\n";
	cout << "Выберите значение от 1 до 2: ";
	if (!(cin >> ws >> n)) {
		checkforcin();
		return;
	}
	if (n != 1 && n != 2) {
		cerr << "Вводите только доступные комманды!\n";
		return;
	}
	if (n == 1) {
		cout << '\n';
		readNumber("Введите массу m: ", m, true);
		cout << '\n';
		readNumber("Введите скорость м/с v: ", v, true);
		cout << '\n';
		readNumber("Введите кинетическую энергию: ", Ek, true);

		if (Ek == 0 && m == 0 || m == 0 && v == 0 || Ek == 0 && v == 0) { cerr << "Не может быть неизвестно два числа! Попробуйте снова...\n"; return;  }

		if (Ek != 0 && m != 0 && v == 0) {
			v = Ek * 2 / m;
			v = sqrt(v);
			cout << '\n';
			cout << "Скорость тела равна: " << v << "м/с\n";
		}
		if (Ek != 0 && v != 0 && m == 0) {
			m = Ek * 2 / pow(v, 2);
			cout << '\n';
			cout << "Масса тела равна: " << m << "кг\n";
		}
		if (m != 0 && v != 0 && Ek == 0) {
			cout << fixed << setprecision(3);
			Ek = (m * pow(v, 2)) / 2;
			cout << '\n';
			cout << "Кинетическая энергия равна: " << Ek << "Дж\n";
		}
	}
	if (n == 2) {
		if (m < 0) return;
		cout << '\n';
		readNumber("Введите высоту в см h: ", h, true);
		cout << '\n';
		readNumber("Введите массу m: ", m, true);
		cout << '\n';
		readNumber("Введите потенциальную энергию: ", Ep, true);
		if ( (Ep == 0 && h == 0) || (Ep == 0 && m == 0) || (m == 0 && h == 0) ) { cerr << "Не может быть неизвестно два числа! Попробуйте снова...\n\n"; return; }
		h = h / Const::h_m;
		if (Ep != 0 && h == 0) {
			h = Ep / (m * Const::g);
			cout << "Высота h: " << h << " м\n";
		}
		if (Ep == 0 && h != 0) {
			Ep = m * Const::g * h;
			cout << "Потеницальная энергия равна: " << Ep << "Дж \n";
		}
		if (h != 0 && Ep != 0 && m == 0) {
			m = Ep / (Const::g * h);
			cout << "Масса равна: " << m << "Кг\n";
		}

	}
}

//Функция дает пользователю выбрать какую функцию вызывать.
void vybor() {
start1:

string s;

	cout << "Если хотите узнать больше информации о программе введите 'guide' \n";
	cout << "Введите желаемую функцию: ";

	getline(cin >> ws, s);
	cout << '\n';

	if (s.empty()) {
		cerr << "Строка не может быть пуста!\n";
		cout << '\n';
		goto start1;
	}

	if ( (s != "guide") && (s != "1") && (s != "2") && (s != "3") && (s != "4") && (s != "exit") && (s != "Exit") && (s != "Guide") && (s != "5") && (s != "6")) cerr << "Вводите только доступные комманды!" << endl << '\n';

	else if (s == "1") {
		cout << "Программа перевода сантиметров в метры.\n";
		cm_to_metres();

	}
	else if (s == "2") {
		cout << "Программа по нахождению плотности\n";
		plotnost();
	}
	else if (s == "3") {
		cout << "Программа по нахождению работы\n";
		Rabota();
	}
	else if (s == "4") {
		cout << "Программа по нахождению давления\n";
		davlenie();
	}
	else if (s == "5") {
		cout << "Сила Архимеда\n";
		Farh();
	}
	else if (s == "6") {
		cout << "Энергия\n";
		Energy();
	}
	else if (s == "guide" || s == "Guide") {
		Guide();
	}
	else if (s == "exit" || s == "Exit") {
		cout << "Завершение программы...\n";
		exit(0);
	}

}
//end


int main() {
	setlocale(LC_ALL, "Russian");
	while (true) {
		vybor();
	}
}

