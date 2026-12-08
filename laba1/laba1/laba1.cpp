#include <iostream>
#include <string>
#include <windows.h>
#include <ctype.h>
#include <fstream> 
#include <vector>
#include <algorithm>
#include <type_traits>

using namespace std;

struct Pipe {
	int id;
	string name;
	double length;
	double diametr;
	bool status;
};

struct Station {
	int id;
	string name;
	int allcex;
	int workcex;
	int specification;
};

template <typename T>
void readValue(T& val) {
	while (true) {
		string s;
		getline(cin, s);
		bool isEmpty = true;
		for (int i = 0; i < s.size(); i++) {
			if (!isspace(static_cast<unsigned char>(s[i]))) {
				isEmpty = false;
				break;
			}
		}
		if (isEmpty) {
			cout << "Ошибка: пустая строка. Введите снова: ";
			continue;
		}

		if constexpr (is_same<T, string>::value) {
			val = s;
			return;
		}
		else {
			bool isValid = true;
			int dotCount = 0;
			for (int i = 0; i < s.size(); i++) {
				char c = s[i];
				if (isspace(static_cast<unsigned char>(c))) continue;
				if (isdigit(static_cast<unsigned char>(c))) continue;
				if (c == '.' && is_same<T, double>::value) {
					dotCount++;
					if (dotCount > 1) { isValid = false; break; }
					continue;
				}
				isValid = false;
				break;
			}
			if (!isValid) {
				cout << "Ошибка: введите число без букв. Снова: ";
				continue;
			}
			try {
				if constexpr (is_same<T, int>::value) val = stoi(s);
				else if constexpr (is_same<T, double>::value) val = stod(s);
				return;
			}
			catch (...) {
				cout << "Ошибка: слишком большое число. Снова: ";
			}
		}
	}
}

void logAction(const string& action) {
	ofstream logFile("log.txt", ios::app);
	if (logFile.is_open()) {
		logFile << action << endl;
		logFile.close();
	}
}

void inputPipe(Pipe& p) {
	cout << "Введите название трубы: ";
	readValue(p.name);
	cout << "Введите длину трубы: ";
	readValue(p.length);
	while (p.length <= 0) {
		cout << "Длина должна быть больше нуля. Введите снова: ";
		readValue(p.length);
	}
	cout << "Введите диаметр трубы: ";
	readValue(p.diametr);
	while (p.diametr <= 0) {
		cout << "Диаметр должен быть больше нуля. Введите снова: ";
		readValue(p.diametr);
	}
	p.status = false;
	cout << "Данные успешно записаны" << '\n';
}

void inputStation(Station& st) {
	cout << "Введите название КС: ";
	readValue(st.name);
	cout << "Введите количество цехов: ";
	readValue(st.allcex);
	while (st.allcex <= 0) {
		cout << "Цехов должно быть больше нуля. Введите снова: ";
		readValue(st.allcex);
	}
	cout << "Введите количество работающих цехов (от 0 до " << st.allcex << "): ";
	readValue(st.workcex);
	while (st.workcex < 0 || st.workcex > st.allcex) {
		cout << "Ошибка! Введите число от 0 до " << st.allcex << ": ";
		readValue(st.workcex);
	}
	cout << "Введите класс станции: ";
	readValue(st.specification);
	while (st.specification <= 0) {
		cout << "Класс должен быть больше нуля. Введите снова: ";
		readValue(st.specification);
	}
	cout << "Данные успешно записаны" << '\n';
}

void printAllPipes(const vector<Pipe>& pipes) {
	if (pipes.empty()) {
		cout << "Список труб пуст." << endl;
		return;
	}
	cout << "\n=== СПИСОК ТРУБ ===" << endl;
	for (const auto& p : pipes) {
		cout << "ID: " << p.id << " | Название: " << p.name
			<< " | Длина: " << p.length << " | Диаметр: " << p.diametr
			<< " | Статус: " << (p.status ? "В ремонте" : "В работе") << endl;
	}
}

void printAllStations(const vector<Station>& stations) {
	if (stations.empty()) {
		cout << "Список КС пуст." << endl;
		return;
	}
	cout << "\n=== Список КС ===" << endl;
	for (const auto& st : stations) {
		cout << "ID: " << st.id << " | Название: " << st.name
			<< " | Всего цехов: " << st.allcex << " | Работает: " << st.workcex
			<< " | Класс: " << st.specification << endl;
	}
}

void deletePipeById(vector<Pipe>& pipes, int id) {
	auto it = remove_if(pipes.begin(), pipes.end(), [id](const Pipe& p) {
		return p.id == id;
		});
	if (it != pipes.end()) {
		pipes.erase(it, pipes.end());
		cout << "Труба с ID " << id << " удалена." << endl;
		logAction("Удалена труба ID: " + to_string(id));
	}
	else {
		cout << "Труба с ID " << id << " не найдена." << endl;
	}
}

void deleteStationById(vector<Station>& stations, int id) {
	auto it = remove_if(stations.begin(), stations.end(), [id](const Station& st) {
		return st.id == id;
		});
	if (it != stations.end()) {
		stations.erase(it, stations.end());
		cout << "КС с ID " << id << " удалена." << endl;
		logAction("Удалена КС ID: " + to_string(id));
	}
	else {
		cout << "КС с ID " << id << " не найдена." << endl;
	}
}

vector<Pipe> searchPipesByName(const vector<Pipe>& pipes, const string& query) {
	vector<Pipe> result;
	for (const auto& p : pipes) {
		if (p.name.find(query) != string::npos) {
			result.push_back(p);
		}
	}
	return result;
}

vector<Pipe> searchPipesByStatus(const vector<Pipe>& pipes, bool inRepair) {
	vector<Pipe> result;
	for (const auto& p : pipes) {
		if (p.status == inRepair) {
			result.push_back(p);
		}
	}
	return result;
}

vector<Station> searchStationsByName(const vector<Station>& stations, const string& query) {
	vector<Station> result;
	for (const auto& st : stations) {
		if (st.name.find(query) != string::npos) {
			result.push_back(st);
		}
	}
	return result;
}

vector<Station> searchStationsByIdlePercent(const vector<Station>& stations, double minIdlePercent) {
	vector<Station> result;
	for (const auto& st : stations) {
		if (st.allcex > 0) {
			double idle = (static_cast<double>(st.allcex - st.workcex) / st.allcex) * 100.0;
			if (idle >= minIdlePercent) {
				result.push_back(st);
			}
		}
	}
	return result;
}

void editPipeById(vector<Pipe>& pipes, int id) {
	for (auto& p : pipes) {
		if (p.id == id) {
			cout << "Текущий статус: " << (p.status ? "В ремонте" : "В работе") << endl;
			cout << "1) Отправить в ремонт\n2) Завершить ремонт\nВыбор: ";
			int choice; readValue(choice);
			while (choice != 1 && choice != 2) {
				cout << "Ошибка! Введите 1 или 2: ";
				readValue(choice);
			}
			p.status = (choice == 1);
			cout << "Статус обновлен." << endl;
			logAction("Отредактирована труба ID: " + to_string(id));
			return;
		}
	}
	cout << "Труба с ID " << id << " не найдена." << endl;
}

void editStationById(vector<Station>& stations, int id) {
	for (auto& st : stations) {
		if (st.id == id) {
			cout << "Сейчас работает цехов: " << st.workcex << " из " << st.allcex << endl;
			cout << "1) Запустить цех\n2) Остановить цех\nВыбор: ";
			int choice; readValue(choice);
			while (choice != 1 && choice != 2) {
				cout << "Ошибка! Введите 1 или 2: ";
				readValue(choice);
			}
			if (choice == 1 && st.workcex < st.allcex) st.workcex++;
			else if (choice == 2 && st.workcex > 0) st.workcex--;
			cout << "Данные обновлены." << endl;
			logAction("Отредактирована КС ID: " + to_string(id));
			return;
		}
	}
	cout << "КС с ID " << id << " не найдена." << endl;
}

void batchEditPipes(vector<Pipe>& pipes) {
	cout << "Поиск труб для пакетного редактирования:" << endl;
	cout << "1) По названию\n2) В ремонте\n3) В работе\nВыбор: ";
	int type;
	readValue(type);
	while (type < 1 || type > 3) {
		cout << "Ошибка! Введите число от 1 до 3: ";
		readValue(type);
	}

	vector<Pipe> found;
	if (type == 1) {
		cout << "Введите часть названия: ";
		string query; readValue(query);
		found = searchPipesByName(pipes, query);
	}
	else if (type == 2) found = searchPipesByStatus(pipes, true);
	else if (type == 3) found = searchPipesByStatus(pipes, false);

	if (found.empty()) {
		cout << "Ничего не найдено." << endl;
		return;
	}

	cout << "Найдено труб: " << found.size() << endl;
	for (const auto& p : found) cout << "ID: " << p.id << " (" << p.name << ")" << endl;

	cout << "\nЧто сделать с найденными трубами?" << endl;
	cout << "1) Отправить все в ремонт\n2) Завершить ремонт у всех\n3) Удалить все найденные\nВыбор: ";
	int action;
	readValue(action);
	while (action < 1 || action > 3) {
		cout << "Ошибка! Введите число от 1 до 3: ";
		readValue(action);
	}

	if (action == 1 || action == 2) {
		bool newStatus = (action == 1);
		for (auto& p : pipes) {
			for (const auto& f : found) {
				if (p.id == f.id) { p.status = newStatus; break; }
			}
		}
		cout << "Статус найденных труб обновлен." << endl;
		logAction("Пакетное изменение статуса труб.");
	}
	else if (action == 3) {
		for (const auto& f : found) deletePipeById(pipes, f.id);
		cout << "Найденные трубы удалены." << endl;
	}
}

void saveToFile(const vector<Pipe>& pipes, const vector<Station>& stations) {
	string filename;
	cout << "Имя файла для сохранения: "; readValue(filename);

	ofstream out(filename);
	if (!out.is_open()) { cout << "Ошибка!" << endl; return; }

	out << pipes.size() << "\n";
	for (const auto& p : pipes)
		out << p.id << "\n" << p.name << "\n" << p.length << "\n" << p.diametr << "\n" << p.status << "\n";

	out << stations.size() << "\n";
	for (const auto& st : stations)
		out << st.id << "\n" << st.name << "\n" << st.allcex << "\n" << st.workcex << "\n" << st.specification << "\n";

	out.close();
	cout << "Сохранено в " << filename << endl;
	logAction("Сохранение в файл: " + filename);
}

void loadFromFile(vector<Pipe>& pipes, vector<Station>& stations, int& nextPipeId, int& nextStationId) {
	string filename;
	cout << "Имя файла для загрузки: "; readValue(filename);

	ifstream in(filename);
	if (!in.is_open()) { cout << "Ошибка: файл не найден!" << endl; return; }

	pipes.clear(); stations.clear();
	int count;

	in >> count; in.ignore(10000, '\n');
	for (int i = 0; i < count; i++) {
		Pipe p;
		in >> p.id; in.ignore(10000, '\n');
		getline(in, p.name);
		in >> p.length >> p.diametr >> p.status; in.ignore(10000, '\n');
		pipes.push_back(p);
		if (p.id >= nextPipeId) nextPipeId = p.id + 1;
	}

	in >> count; in.ignore(10000, '\n');
	for (int i = 0; i < count; i++) {
		Station st;
		in >> st.id; in.ignore(10000, '\n');
		getline(in, st.name);
		in >> st.allcex >> st.workcex >> st.specification; in.ignore(10000, '\n');
		stations.push_back(st);
		if (st.id >= nextStationId) nextStationId = st.id + 1;
	}
	in.close();
	cout << "Загружено из " << filename << endl;
	logAction("Загрузка из файла: " + filename);
}

int main()
{
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);

	vector<Pipe> pipes;
	vector<Station> stations;
	int nextPipeId = 1;
	int nextStationId = 1;

	logAction("--- Программа запущена ---");

	while (true) {
		cout << "\n---------------------------------------------------------------------------------";
		cout << '\n' << "1) Добавить трубу" << endl;
		cout << "2) Добавить КС" << endl;
		cout << "3) Просмотр всех объектов" << endl;
		cout << "4) Редактировать трубу по ID" << endl;
		cout << "5) Редактировать КС по ID" << endl;
		cout << "6) Пакетное редактирование труб" << endl;
		cout << "7) Поиск труб" << endl;
		cout << "8) Поиск КС" << endl;
		cout << "9) Удалить трубу по ID" << endl;
		cout << "10) Удалить КС по ID" << endl;
		cout << "11) Сохранить в файл" << endl;
		cout << "12) Загрузить из файла" << endl;
		cout << "0) Выход" << endl;
		cout << "Введите число: ";

		int vvod;
		readValue(vvod);

		if (vvod < 0 || vvod > 12) {
			cout << "Неверный пункт меню!" << endl;
			continue;
		}

		cout << "---------------------------------------------------------------------------------" << '\n';

		switch (vvod) {
		case 1: {
			Pipe newPipe;
			newPipe.id = nextPipeId++;
			inputPipe(newPipe);
			pipes.push_back(newPipe);
			cout << "Труба успешно добавлена (ID: " << newPipe.id << ")" << endl;
			logAction("Добавлена труба ID: " + to_string(newPipe.id));
			break;
		}
		case 2: {
			Station newStation;
			newStation.id = nextStationId++;
			inputStation(newStation);
			stations.push_back(newStation);
			cout << "КС успешно добавлена (ID: " << newStation.id << ")" << endl;
			logAction("Добавлена КС ID: " + to_string(newStation.id));
			break;
		}
		case 3:
			printAllPipes(pipes);
			printAllStations(stations);
			break;
		case 4: {
			cout << "Введите ID трубы: "; int id; readValue(id);
			editPipeById(pipes, id);
			break;
		}
		case 5: {
			cout << "Введите ID КС: "; int id; readValue(id);
			editStationById(stations, id);
			break;
		}
		case 6:
			batchEditPipes(pipes);
			break;
		case 7: {
			cout << "Поиск труб:" << endl;
			cout << "1) По названию\n2) В ремонте\n3) В работе\nВыбор: ";
			int type; readValue(type);
			while (type < 1 || type > 3) {
				cout << "Ошибка! Введите число от 1 до 3: ";
				readValue(type);
			}
			vector<Pipe> found;
			if (type == 1) {
				cout << "Введите часть названия: "; string query; readValue(query);
				found = searchPipesByName(pipes, query);
			}
			else if (type == 2) found = searchPipesByStatus(pipes, true);
			else if (type == 3) found = searchPipesByStatus(pipes, false);

			if (found.empty()) cout << "Ничего не найдено." << endl;
			else {
				cout << "Найдено труб: " << found.size() << endl;
				printAllPipes(found);
				logAction("Выполнен поиск труб.");
			}
			break;
		}
		case 8: {
			cout << "Поиск КС:" << endl;
			cout << "1) По названию\n2) По проценту простоя\nВыбор: ";
			int type; readValue(type);
			while (type < 1 || type > 2) {
				cout << "Ошибка! Введите число от 1 до 2: ";
				readValue(type);
			}
			vector<Station> found;
			if (type == 1) {
				cout << "Введите часть названия: "; string query; readValue(query);
				found = searchStationsByName(stations, query);
			}
			else if (type == 2) {
				cout << "Введите минимальный процент простоя: "; double percent; readValue(percent);
				found = searchStationsByIdlePercent(stations, percent);
			}

			if (found.empty()) cout << "Ничего не найдено." << endl;
			else {
				cout << "Найдено КС: " << found.size() << endl;
				printAllStations(found);
				logAction("Выполнен поиск КС.");
			}
			break;
		}
		case 9: {
			cout << "Введите ID трубы для удаления: "; int delId; readValue(delId);
			deletePipeById(pipes, delId);
			break;
		}
		case 10: {
			cout << "Введите ID КС для удаления: "; int delId; readValue(delId);
			deleteStationById(stations, delId);
			break;
		}
		case 11:
			saveToFile(pipes, stations);
			break;
		case 12:
			loadFromFile(pipes, stations, nextPipeId, nextStationId);
			break;
		case 0:
			cout << "Выход из программы. До свидания!" << endl;
			logAction("--- Программа завершена ---");
			return 0;
		}
	}
}