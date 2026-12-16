#include "tcp_server.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>

static int on_receive_callback(int client_fd, char *buffer, size_t length);

int main(void) {
  tcp_server_set_receive_callback(on_receive_callback);
  int status = tcp_server_init(8080);
  
  if (status == -1) {
    printf("error = %d\n", errno);
  }

  return 0;
}

static int on_receive_callback(int client_fd, char *buffer, size_t length) {
  printf("\nServer received %zd bytes\n\n", length);
  printf("Received = ");
  fwrite(buffer, 1, length, stdout);
  printf("\n\n");
  
  /**
   *    Process request bytes here
   *    http parser should parse the bytes 
   *    according to the spec.
   */

  const char *response =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/html; charset=UTF-8\r\n"
    "Content-Length: 2203\r\n"
    "Connection: keep-alive\r\n"
    "\r\n"
    "<!DOCTYPE html>\n"
    "<html lang=\"en\">\n"
    "<head>\n"
    "    <meta charset=\"UTF-8\">\n"
    "    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
    "    <title>My HTTP Server</title>\n"
    "    <style>\n"
    "        * { box-sizing: border-box; }\n"
    "        body {\n"
    "            margin: 0;\n"
    "            min-height: 100vh;\n"
    "            display: flex;\n"
    "            flex-direction: column;\n"
    "            justify-content: center;\n"
    "            align-items: center;\n"
    "            background: #0f172a;\n"
    "            color: #f8fafc;\n"
    "            font-family: system-ui, sans-serif;\n"
    "            padding: 20px;\n"
    "        }\n"
    "        .card {\n"
    "            background: #1e293b;\n"
    "            padding: 48px;\n"
    "            border-radius: 20px;\n"
    "            text-align: center;\n"
    "            max-width: 600px;\n"
    "            width: 100%;\n"
    "            border: 1px solid #334155;\n"
    "            box-shadow: 0 20px 50px rgba(0,0,0,0.3);\n"
    "        }\n"
    "        h1 { font-size: 42px; margin: 0 0 16px; }\n"
    "        p { color: #94a3b8; line-height: 1.6; }\n"
    "        .status {\n"
    "            display: inline-block;\n"
    "            background: #064e3b;\n"
    "            color: #86efac;\n"
    "            padding: 10px 20px;\n"
    "            border-radius: 50px;\n"
    "            margin: 16px 0;\n"
    "        }\n"
    "        .details {\n"
    "            display: flex;\n"
    "            justify-content: space-around;\n"
    "            gap: 20px;\n"
    "            border-top: 1px solid #334155;\n"
    "            padding-top: 24px;\n"
    "            margin-top: 24px;\n"
    "        }\n"
    "        .details strong {\n"
    "            display: block;\n"
    "            color: #38bdf8;\n"
    "            font-size: 22px;\n"
    "        }\n"
    "        .details span { color: #94a3b8; font-size: 13px; }\n"
    "        footer { color: #64748b; margin-top: 24px; }\n"
    "    </style>\n"
    "</head>\n"
    "<body>\n"
    "    <main class=\"card\">\n"
    "        <h1>Hello, World!</h1>\n"
    "        <p>Served by a custom HTTP server built from scratch in C.</p>\n"
    "        <div class=\"status\">&#9679; 200 OK &mdash; Server is running</div>\n"
    "        <div class=\"details\">\n"
    "            <div><strong>HTTP/1.1</strong><span>Protocol</span></div>\n"
    "            <div><strong>C</strong><span>Language</span></div>\n"
    "            <div><strong>TCP</strong><span>Transport</span></div>\n"
    "        </div>\n"
    "    </main>\n"
    "    <footer>Built from scratch. No frameworks.</footer>\n"
    "</body>\n"
    "</html>\n";
  

  int status = tcp_server_send(client_fd, response, strlen(response));
  printf("Server sent %lu bytes\n", strlen(response));
  printf("==========================================================================\n");
  return status;
}