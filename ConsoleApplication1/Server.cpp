#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>


int countSpaces(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return -1; 
    int count = 0;
    char ch;
    while (file.get(ch)) {
        if (ch == ' ') count++;
    }
    return count;
}

int main() {
    setlocale(LC_ALL, "Russian");

  
    HANDLE hMap = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, 1024, "MyFileMapping");
    if (!hMap) { std::cerr << "Ошибка создания памяти!" << std::endl; return 1; }

    char* pBuf = (char*)MapViewOfFile(hMap, FILE_MAP_ALL_ACCESS, 0, 0, 1024);
    if (!pBuf) { CloseHandle(hMap); return 1; }


    HANDLE hEvtReq = CreateEventA(NULL, FALSE, FALSE, "Evt_Request");
    HANDLE hEvtRes = CreateEventA(NULL, FALSE, FALSE, "Evt_Response");
    HANDLE hEvtExit = CreateEventA(NULL, FALSE, FALSE, "Evt_Exit");

    HANDLE waitEvents[] = { hEvtReq, hEvtExit };

    std::cout << "--- СЕРВЕР ЗАПУЩЕН ---" << std::endl;
    std::cout << "Ожидание команд от клиента..." << std::endl;

    while (true) {
      
        DWORD dwWait = WaitForMultipleObjects(2, waitEvents, FALSE, INFINITE);

        if (dwWait == WAIT_OBJECT_0 + 1) {
            std::cout << "Получен сигнал завершения. Выход..." << std::endl;
            break;
        }

        std::string filename(pBuf);
        std::cout << "Запрос на файл: " << filename << std::endl;

      
        int spaces = countSpaces(filename);
        std::string response;
        if (spaces == -1) {
            response = "Ошибка: Файл не найден или занят!";
        }
        else {
            response = "Успех: Найдено пробелов: " + std::to_string(spaces);
        }

        memcpy(pBuf, response.c_str(), response.size() + 1);
        SetEvent(hEvtRes);
    }

    UnmapViewOfFile(pBuf);
    CloseHandle(hMap);
    CloseHandle(hEvtReq); CloseHandle(hEvtRes); CloseHandle(hEvtExit);
    return 0;
}
