#include <iostream>
#include <string>
#include <unistd.h>

extern "C" void handle_web_rpc(int client_fd) {
    std::string html = 
        "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n"
        "<!DOCTYPE html><html><head><title>Ghost Init UI</title></head>"
        "<body><h1>ARM64 Ghost Init Control</h1>"
        "<p>Status: Active</p>"
        "<button onclick='location.reload()'>Reload Status</button>"
        "</body></html>";
    
    write(client_fd, html.c_str(), html.length());
}

