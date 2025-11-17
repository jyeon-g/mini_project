#pragma once
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>


class Todo {
private:
	int id;
	std::string title;
	bool isDone;
	int priority;

public:
	Todo(int _id, std::string _title, int _priority)
		: id(_id), title(_title), priority(_priority), isDone(false) {
	}

	int getId() const { return id; }
	std::string getTitle() const { return title; }
	bool getDone() const { return isDone; }
	int getPriority() const { return priority; }

	void markDone() { isDone = true; }
};

class TodoManager {
private:
	std::vector<Todo> list;
	int nextId = 1;

public:
	void addTodo() {
		std::cin.ignore();
		std::string title;
		int priority;

		std::cout << "할 일 제목 : ";
		std::getline(std::cin, title);

		std::cout << "우선순위(1 = 높음, 5 = 낮음): ";
		std::cin >> priority;

		list.emplace_back(nextId++, title, priority);
		std::cout << "추가 완료!\n";
	};

	void deleteTodo() {
		int id;
		std::cout << "삭제할 ID : ";
		std::cin >> id;

		auto it = remove_if(list.begin(), list.end(),
			[&](Todo& t) {return t.getId() == id; });

		if (it != list.end()) {
			list.erase(it, list.end());
			std::cout << "삭제 완료 !\n";
		}
		else {
			std::cout << "ID를 찾을 수 없습니다.\n";
		}
	};



	void showTodos() {
		if (list.empty()) {
			std::cout << "할 일이 없습니다. \n";
			return;
		}
		for (auto& t : list) {
			std::cout << "[" << t.getId() << "]"
				<< t.getTitle()
				<< " | 우선순위 : " << t.getPriority()
				<< " | 완료 : " << (t.getDone() ? "O" : "X") << std::endl;
		}
	};

	void markDone() {
		int id;
		std::cout << "완료 처리할 ID : ";
		std::cin >> id;

		for (auto& t : list) {
			if (t.getId() == id) {
				t.markDone();
				std::cout << "완료 처리됨!\n";
				return;
			}
		}
		std::cout << "ID를 찾을 수 없습니다. \n";
	};



	void sortByPriority() {
		sort(list.begin(), list.end(), [](Todo& a, Todo& b) {
			return a.getPriority() < b.getPriority();
			});
		std::cout << "우선순위로 정렬 완료!\n";
	};


	void saveToFile() {
		std::ofstream fout("todo.txt");
		for (auto& t : list) {
			fout << t.getId() << "\n"
				<< t.getTitle() << "\n"
				<< t.getPriority() << "\n"
				<< t.getDone() << "\n";
		}
		std::cout << "파일 저장 완료!\n";
	};

	void loadFromFile() {
		std::ifstream fin("todo.txt");
		if (!fin.is_open()) {
			std::cout << "파일이 없습니다. \n";
			return;
		}
		list.clear();
		nextId = 1;

		while (true) {
			int id, priority, done;
			std::string title;

			if (!(fin >> id)) break;
			fin.ignore();
			std::getline(fin, title);
			fin >> priority >> done;

			Todo t(id, title, priority);
			if (done) t.markDone();
			list.push_back(t);

			nextId = std::max(nextId, id + 1);
		}
		std::cout << "파일 로드 완료! \n";
	};

};
