
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <map>
#include "HabitManager.h"
#include "FileManager.h"
#include "User.h"

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
typedef SOCKET Socket;
#define CLOSESOCKET closesocket
#else
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
typedef int Socket;
#define INVALID_SOCKET (-1)
#define SOCKET_ERROR (-1)
#define CLOSESOCKET close
#endif

using namespace std;

string jsonEscape(const string& value) {
    string out;
    for (char c : value) {
        if (c == '"' || c == '\\') out += '\\';
        if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else out += c;
    }
    return out;
}

string getString(const string& body, const string& key, const string& fallback = "") {
    string find = "\"" + key + "\"";
    size_t p = body.find(find);
    if (p == string::npos) return fallback;
    p = body.find(':', p + find.size());
    if (p == string::npos) return fallback;
    p = body.find('"', p + 1);
    if (p == string::npos) return fallback;
    string result;
    for (++p; p < body.size(); ++p) {
        if (body[p] == '\\' && p + 1 < body.size()) {
            ++p;
            if (body[p] == 'n') result += '\n';
            else result += body[p];
        } else if (body[p] == '"') break;
        else result += body[p];
    }
    return result;
}

int getInt(const string& body, const string& key, int fallback = 0) {
    string find = "\"" + key + "\"";
    size_t p = body.find(find);
    if (p == string::npos) return fallback;
    p = body.find(':', p + find.size());
    if (p == string::npos) return fallback;
    ++p;
    while (p < body.size() && body[p] == ' ') ++p;
    if (p >= body.size()) return fallback;
    return atoi(body.c_str() + p);
}

string response(bool ok, const string& message = "") {
    return string("{\"ok\":") + (ok ? "true" : "false") +
        ",\"message\":\"" + jsonEscape(message) + "\"}";
}

string stateJson(HabitManager& manager, User& user) {
    HabitList& list = manager.getHabits();
    int daily = 0, weekly = 0, totalStreak = 0;
    ostringstream out;
    out << "{\"ok\":true,\"username\":\"" << jsonEscape(user.getUsername()) << "\",\"habits\":[";
    for (int i = 1; i <= list.getCount(); ++i) {
        Habit* h = list.getAt(i);
        if (i > 1) out << ",";
        if (h->getType() == "Daily") daily++; else weekly++;
        totalStreak += recursiveStreak(h->getStreak());
        int progress = h->getGoal() > 0 ? h->getStreak() * 100 / h->getGoal() : 0;
        if (progress > 100) progress = 100;
        out << "{\"id\":" << i
            << ",\"name\":\"" << jsonEscape(h->getName())
            << "\",\"category\":\"" << jsonEscape(h->getCategory())
            << "\",\"type\":\"" << h->getType()
            << "\",\"goal\":" << h->getGoal()
            << ",\"streak\":" << h->getStreak()
            << ",\"longest\":" << h->getLongestStreak()
            << ",\"priority\":" << h->getPriority()
            << ",\"lastCompleted\":" << (long long)h->getLastCompleted()
            << ",\"progress\":" << progress << "}";
    }
    PriorityHabitQueue priorityQueue;
    for (int i = 1; i <= list.getCount(); ++i) {
        Habit* h = list.getAt(i);
        priorityQueue.insertQueue(h->getName(), h->getPriority());
    }
    out << "],\"priorityOrder\":[";
    string priorityName;
    bool firstPriority = true;
    while (priorityQueue.removeNext(priorityName)) {
        if (!firstPriority) out << ",";
        firstPriority = false;
        out << "\"" << jsonEscape(priorityName) << "\"";
    }
    out << "],\"stats\":{\"total\":" << list.getCount()
        << ",\"daily\":" << daily << ",\"weekly\":" << weekly
        << ",\"streaks\":" << totalStreak << "}}";
    return out.str();
}

string readFile(const string& path) {
    ifstream file(path.c_str(), ios::binary);
    if (!file) return "";
    ostringstream data;
    data << file.rdbuf();
    return data.str();
}

string mimeType(const string& path) {
    if (path.size() >= 5 && path.substr(path.size()-5) == ".html") return "text/html; charset=utf-8";
    if (path.size() >= 4 && path.substr(path.size()-4) == ".css") return "text/css; charset=utf-8";
    if (path.size() >= 3 && path.substr(path.size()-3) == ".js") return "application/javascript; charset=utf-8";
    return "text/plain; charset=utf-8";
}

void sendResponse(Socket client, int status, const string& type, const string& body) {
    string statusText = status == 200 ? "OK" : status == 404 ? "Not Found" : "Bad Request";
    ostringstream head;
    head << "HTTP/1.1 " << status << " " << statusText << "\r\n"
         << "Content-Type: " << type << "\r\n"
         << "Content-Length: " << body.size() << "\r\n"
         << "Connection: close\r\n"
         << "Access-Control-Allow-Origin: *\r\n\r\n";
    string packet = head.str() + body;
    send(client, packet.c_str(), (int)packet.size(), 0);
}

int main() {
#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        cerr << "Could not start Windows networking." << endl;
        return 1;
    }
#endif
    Socket serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        cerr << "Could not create server socket." << endl;
        return 1;
    }

    int reuse = 1;
#ifdef _WIN32
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof(reuse));
#else
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
#endif
    sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(3000);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (::bind(serverSocket, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR ||
        listen(serverSocket, 10) == SOCKET_ERROR) {
        cerr << "Could not open port 3000. Close any other server using it." << endl;
        CLOSESOCKET(serverSocket);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    HabitManager manager;
    FileManager files;
    User user;
    files.loadData(manager);
    string savedName = files.loadUser();
    if (!savedName.empty()) user.setUsername(savedName);

    cout << "Smart Habit Tracker is running at http://localhost:3000" << endl;
    cout << "Keep this window open while using the website. Press Ctrl+C to stop." << endl;

    while (true) {
        Socket client = accept(serverSocket, NULL, NULL);
        if (client == INVALID_SOCKET) continue;

        string request;
        char buffer[4096];
        int received;
        size_t headerEnd = string::npos;
        while ((received = recv(client, buffer, sizeof(buffer), 0)) > 0) {
            request.append(buffer, received);
            headerEnd = request.find("\r\n\r\n");
            if (headerEnd != string::npos) break;
            if (request.size() > 65536) break;
        }

        if (headerEnd == string::npos) {
            sendResponse(client, 400, "text/plain", "Bad request");
            CLOSESOCKET(client);
            continue;
        }

        string headers = request.substr(0, headerEnd);
        istringstream firstLine(headers);
        string method, path, version;
        firstLine >> method >> path >> version;

        size_t contentLength = 0;
        size_t cl = headers.find("Content-Length:");
        if (cl != string::npos) contentLength = (size_t)atoi(headers.c_str() + cl + 15);

        size_t bodyStart = headerEnd + 4;
        while (request.size() < bodyStart + contentLength) {
            received = recv(client, buffer, sizeof(buffer), 0);
            if (received <= 0) break;
            request.append(buffer, received);
        }
        string body = request.substr(bodyStart, contentLength);

        if (method == "OPTIONS") {
            sendResponse(client, 200, "text/plain", "");
        }
        else if (path.find("/api/") == 0) {
            string result;
            bool ok = true;
            if (path == "/api/state" && method == "GET") {
                result = stateJson(manager, user);
            } else {
                int id = getInt(body, "id");
                if (path == "/api/user") {
                    string name = getString(body, "username");
                    if (name.empty()) { ok = false; result = response(false, "Please enter a username."); }
                    else { user.setUsername(name); files.saveUser(user); result = response(true, "Username saved."); }
                }
                else if (path == "/api/add") {
                    ok = manager.webAddHabit(getString(body,"name"), getString(body,"category"),
                        getInt(body,"type"), getInt(body,"goal"), getInt(body,"priority"));
                    result = response(ok, ok ? "Habit added successfully." : "Please enter valid habit details.");
                }
                else if (path == "/api/edit") {
                    ok = manager.webEditHabit(id, getString(body,"name"), getString(body,"category"),
                        getInt(body,"type"), getInt(body,"goal"), getInt(body,"priority"));
                    result = response(ok, ok ? "Habit updated successfully." : "Could not update habit.");
                }
                else if (path == "/api/delete") {
                    ok = manager.webDeleteHabit(id);
                    result = response(ok, ok ? "Habit deleted." : "Habit not found.");
                }
                else if (path == "/api/complete") {
                    string message = manager.webCompleteHabit(id);
                    ok = message == "Habit completed successfully.";
                    result = response(ok, message);
                }
                else if (path == "/api/undo") {
                    string message = manager.webUndo();
                    ok = message == "Last completion undone.";
                    result = response(ok, message);
                }
                else if (path == "/api/redo") {
                    string message = manager.webRedo();
                    ok = message == "Last completion redone.";
                    result = response(ok, message);
                }
                else if (path == "/api/queue/create") {
                    manager.webMakeQueue();
                    result = response(true, "Daily task queue created.");
                }
                else if (path == "/api/queue/next") {
                    string next = manager.webNextQueue();
                    ok = !next.empty();
                    result = response(ok, ok ? "Next task: " + next : "Daily queue is empty. Create it first.");
                }
                else if (path == "/api/save") {
                    files.saveData(manager);
                    files.saveUser(user);
                    result = response(true, "Data saved.");
                }
                else {
                    result = response(false, "Unknown API request.");
                    ok = false;
                }
                if (path != "/api/user" && path != "/api/queue/create" && path != "/api/queue/next")
                    files.saveData(manager);
            }
            sendResponse(client, 200, "application/json; charset=utf-8", result);
        }
        else if (method == "GET") {
            string filePath = path == "/" ? "frontend/index.html" :
                path == "/styles.css" ? "frontend/styles.css" :
                path == "/app.js" ? "frontend/app.js" : "";
            string data = filePath.empty() ? "" : readFile(filePath);
            if (data.empty()) sendResponse(client, 404, "text/plain", "File not found");
            else sendResponse(client, 200, mimeType(filePath), data);
        }
        else {
            sendResponse(client, 404, "text/plain", "Not found");
        }
        CLOSESOCKET(client);
    }

    CLOSESOCKET(serverSocket);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
