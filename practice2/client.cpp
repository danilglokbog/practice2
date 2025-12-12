#include <iostream>
#include <cstring>
#include <sstream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

int main() {
    int client = socket(AF_INET, SOCK_STREAM, 0);
    if (client == -1) {
        cout << "НЕУДАЧА! Не удалось создать клиентский сокет" << '\n';
        return 1;
    } 
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(7432);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);
    if (connect(client, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        cout << "НЕУДАЧА! Не удалось подключиться к серверу" << '\n';
        close(client);
        return 1;
    }
    char message[512] = {0};
    int bytesReceived = read(client, message, 512);
    if (bytesReceived > 0) {
        cout << message;
    }
    cout << "Доступные таблицы и колонки:"  << '\n';
    cout << "1. Таблица: table1"  << '\n';
    cout << "   Колонки: table1_pk, users, adress, bog, hobby"  << '\n';
    cout << "2. Таблица: table2"  << '\n';
    cout << "   Колонки: table2_pk, films, name"  << '\n';
    cout << "Лимит строк в файле: 3"  << '\n';
    cout << "Схема: Schema_1"  << '\n';
    cout << "Примеры команд:"  << '\n';
    cout << "INSERT INTO table1 VALUES ('Danil', 'Novosibirsk', 'bog1', 'reading')"  << '\n';
    cout << "SELECT table1.users, table2.films FROM table1, table2 WHERE table1.users = 'Danil'"  << '\n';
    cout << "DELETE FROM table1 WHERE users = 'Danil'"  << '\n';
    cout << "выход"  << '\n';
    memset(message, 0, sizeof(message));
    while (true) {
        cout << "Уважаемый пользователь, введите SQL команду: ";
        string userInput;
        getline(cin, userInput);
        userInput += "\n";
        send(client, userInput.c_str(), userInput.length(), 0);
        stringstream inputStream(userInput);
        string commandWord;
        inputStream >> commandWord; 
        if (commandWord == "выход") {
            break;
        }  
        int bytesReceived = read(client, message, 512);
        if (bytesReceived <= 0) {
            cout << "Соединение с сервером потеряно" << '\n';
            break;
        }
        cout << "Ответ сервера: " << message;
        memset(message, 0, sizeof(message));
    }
    close(client);
    return 0;
}