#include <iostream>
#include <iomanip>
#include <string>
#include <Windows.h>
using namespace std;

enum Specialty { KN, IT, ME, FI, TN};

string specStr[] = {
	"Комп'ютерні науки",
	"Інформатика",
	"Математика та економіка",
	"Фізика та інформатика",
	"Трудове навчання"
};

struct Student {
	string prizv;
	int kurs;
	Specialty spec;
	int physics;
	int math;
	int informatics;

	union {
		int programming; // KN
		int nummeth; // IT
		int pedagogics; // ME, FI, TN
	};
};
void Create(Student* p, int N);
void Print(Student* p, int N);
double Avg(const Student& p);
int Third(const Student& p);
bool Reversed(const Student& a, const Student& b);
void Sort(Student* p, int N);
void IndexSort(Student* p, int N, int* I);
int BinarySearch(Student* p, int* I, int N, string prizv, double avg, int third);

	




	int main() {
		SetConsoleCP(1251);
		SetConsoleOutputCP(1251);

		int N;
		cout << "Введіть кількість студентів: ";
		cin >> N;

		Student* p = new Student[N];
		int* I = new int[N];

		int menuItem;
		do {
			cout << "\n\nМеню:\n";
			cout << "1 - Введення даних\n";
			cout << "2 - Вивід даних\n";
			cout << "3 - Фізичне впорядкування\n";
			cout << "4 - Індексне впорядкування\n";
			cout << "5 - Бінарний пошук\n";
			cout << "0 - Вихід\n";

			cout << "Ваш вибір: ";
			cin >> menuItem;

			switch (menuItem)
			{
			case 1:
				Create(p, N);
				break;
			case 2:
				Print(p, N);
				break;
			case 3:
				Sort(p, N);
				cout << "Масив фізично відсортовано.\n";
				break;
			case 4:
				IndexSort(p, N, I);
				cout << "Індексний масив побудовано.\n";
				cout << "Індексний порядок: ";
				for (int i = 0; i < N; i++) cout << I[i] + 1 << " ";
				cout << endl;
				break;
			case 5: {
				string prizv;
				double avg;
				int third;

				cin.get();
				cin.sync();

				cout << "Введіть прізвище: ";
				getline(cin, prizv);

				cout << "Введіть середній бал: ";
				cin >> avg;

				cout << "Введіть третю оцінку: ";
				cin >> third;

				int pos = BinarySearch(p, I, N, prizv, avg, third);

				if (pos != -1)
					cout << "Студента знайдено (після фізичного сортування) у позиції " << pos + 1 << endl;
				else
					cout << "Студента НЕ знайдено.\n";
			}
				  break;
			}

		} while (menuItem != 0);

		delete[] p;
		delete[] I;
		return 0;
	}


	double  Avg(const Student& p) {
		return (p.physics + p.math + p.informatics + Third(p)) / 4.0;
	}

	int Third(const Student& p)
	{
		if (p.spec == KN) return p.programming;
		if (p.spec == IT) return p.nummeth;
		return p.pedagogics;
	}

	void Create(Student* p, int N)
	{
		int spec;
		for (int i = 0; i < N; i++)
		{
			cout << "Student № " << i + 1 << ":" << endl;

			cin.get();
			cin.sync();

			cout << " прізвище: ";
			getline(cin, p[i].prizv);
			cout << " курс: "; cin >> p[i].kurs;

			cout << " Спеціальність ( 1 - Fi 2 - MA 3 - IN)";
			cin >> spec;
			p[i].spec = (Specialty)spec;

			cout << " Оцінка з Фізики ";
			cin >> p[i].physics;

			cout << " Оцінка з Матеематки ";
			cin >> p[i].math;

			cout << " Оцінка з Інформатки ";
			cin >> p[i].informatics;

			if (spec == KN)
			{
				cout << "Оцінка з програмування";
				cin >> p[i].programming;
			}
			else if (spec == IT)
			{
				cout << "Оцінка з цифрових методів";
				cin >> p[i].nummeth;

			}
			else {
				cout << "Оцінка з педагогіки";
				cin >> p[i].pedagogics;
			}
		}


	}
	void Print(Student* p, int N)
	{
		cout << "========================================================================\n";
		cout << "| № | Прізвище        | Курс | Спец.            | Фіз | Мат | Інф | Сер.б |\n";
		cout << "------------------------------------------------------------------------\n";

		for (int i = 0; i < N; i++)
		{
			cout << "| " << setw(2) << i + 1 << " "
				<< "| " << setw(16) << left << p[i].prizv
				<< "| " << setw(4) << p[i].kurs << " "
				<< "| " << setw(17) << left << specStr[p[i].spec]
				<< "| " << setw(6) << p[i].physics
				<< "| " << setw(10) << p[i].math
				<< "| " << setw(12) << p[i].informatics;

			if (p[i].spec == KN)
				cout << " | " << setw(4) << p[i].programming << " | --- | --- ";
			else if (p[i].spec == IT)
				cout << " | " << setw(4) << p[i].nummeth << " | --- | --- ";
			else
				cout << " | " << setw(4) << p[i].pedagogics << " | --- | --- ";

			cout << " | " << setw(8) << fixed << setprecision(2) << Avg(p[i]) << "\n";
		}
		cout << "===========================================================================================================\n";
	}


	bool Reversed(const Student& a, const Student& b)
	{
		double A = Avg(a), B = Avg(b);
		if (A != B) return A > B;
		if (Third(a) != Third(b)) return Third(a) > Third(b);
		return a.prizv > b.prizv;   // зворотний порядок
	}

	void Sort(Student* p, int N)
	{
		for (int i = 0; i < N - 1; i++)
			for (int j = 0; j < N - i - i; j++)
				if (Reversed(p[j + 1], p[j]))
					swap(p[j], p[j + 1]);
	}
	void IndexSort(Student* p, int N, int* I)
	{
		for (int i = 0; i < N; i++)
			I[i] = i;

		for (int i = 0; i < N - 1; i++)
			for (int j = 0; j < N - i - 1; j++)
				if (Reversed(p[I[j + 1]], p[I[j]]))
					swap(I[j], I[j + 1]);

	}
	int BinarySearch(Student* p, int* I, int N, string prizv, double avg, int third)
	{
		int L = 0, R = N - 1;

		while (L <= R) {
			int mid = (L + R) / 2;
			Student x = p[I[mid]];

			double A = Avg(x);
			int T = Third(x);

			if (x.prizv == prizv && abs(A - avg) < 1e-9 && T == third)
				return mid;

			// логіка порівняння така сама як у Greater()
			if (A > avg || (A == avg && (T > third || (T == third && x.prizv > prizv))))
				L = mid + 1;
			else
				R = mid - 1;
		}
		return -1;


	}


	