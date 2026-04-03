#include <iostream>
#include <string>
#include <windows.h>

int main() {
    setlocale(LC_ALL, "Russian");

   
    Sleep(500);

   
    HANDLE hMap = OpenFileMappingA(FILE_MAP_ALL_ACCESS, FALSE, "MyFileMapping");
    if (!hMap) {
        std::cerr << "СЕРВЕР НЕ НАЙДЕН! Сначала запустите сервер." << std::endl;
        system("pause");
        return 1;
    }

    char* pBuf = (char*)MapViewOfFile(hMap, FILE_MAP_ALL_ACCESS, 0, 0, 1024);

 
    HANDLE hEvtReq = OpenEventA(EVENT_ALL_ACCESS, FALSE, "Evt_Request");
    HANDLE hEvtRes = OpenEventA(EVENT_ALL_ACCESS, FALSE, "Evt_Response");
    HANDLE hEvtExit = OpenEventA(EVENT_ALL_ACCESS, FALSE, "Evt_Exit");

    if (!hEvtReq || !hEvtRes || !hEvtExit) {
        std::cerr << "Ошибка открытия событий!" << std::endl;
        return 1;
    }

    std::string input;
    while (true) {
        std::cout << "Введите имя файла (или 'exit' для выхода): ";
        std::getline(std::cin, input);

        if (input == "exit") {
            SetEvent(hEvtExit);
            break;
        }

     
        memcpy(pBuf, input.c_str(), input.size() + 1);
        SetEvent(hEvtReq); 

       
        std::cout << "Ожидание ответа от сервера..." << std::endl;
        WaitForSingleObject(hEvtRes, INFINITE);

        std::cout << "ОТВЕТ СЕРВЕРА: " << pBuf << "\n" << std::endl;
    }

    UnmapViewOfFile(pBuf);
    CloseHandle(hMap);
    CloseHandle(hEvtReq); CloseHandle(hEvtRes); CloseHandle(hEvtExit);
    return 0;
}
