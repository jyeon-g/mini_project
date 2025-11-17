#include "Todo.h"

int main() {
	TodoManager tm;
	int choice;

	while (true) {
		std::cout << "\n ====== TODO LIST ======\n";
		std::cout << "1. 추가\n";
		std::cout << "2. 목록 보기\n";
		std::cout << "3. 삭제 \n";
		std::cout << "4. 완료 체크 \n";
		std::cout << "5. 우선순위 정렬\n";
		std::cout << "6. 파일 저장\n";
		std::cout << "7. 파일 로드\n";
		std::cout << "8. 종료\n";
		std::cout << ">> ";

		std::cin >> choice;

		switch (choice) {
		case 1: tm.addTodo(); break;
		case 2: tm.showTodos(); break;
		case 3: tm.deleteTodo(); break;
		case 4: tm.markDone(); break;
		case 5: tm.sortByPriority(); break;
		case 6: tm.saveToFile(); break;
		case 7: tm.loadFromFile(); break;
		case 0: return 0;
		default: std::cout << "잘못된 입력\n"; break;
		}
	}

}