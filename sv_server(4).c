#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

struct sinh_vien{
    int MSSV;
    char ten[100];
    char ngay_sinh[40];
    float diem_trung_binh;
};

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <PORT> <LOG_FILE>\n", argv[0]);
        return 1;
    }

    int port = atoi(argv[1]);
    char *filename = argv[2];

    int listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    bind(listener, (struct sockaddr*)&addr, sizeof(addr));
    listen(listener, 5);

    printf("Waiting for client...\n");

    struct sockaddr_in client_addr;
    int client_addr_len = sizeof(client_addr);

    int client = accept(listener, (struct sockaddr*)&client_addr, &client_addr_len);

    printf("Client connected: %s:%d\n",
           inet_ntoa(client_addr.sin_addr),
           ntohs(client_addr.sin_port));

    FILE *log_file = fopen(filename, "a"); // append
    if (log_file == NULL) {
        perror("fopen");
        return 1;
    }

    struct sinh_vien sv;

    while (1) {
        int n = recv(client, &sv, sizeof(sv), 0);
        if (n <= 0) break;

        // Lấy thời gian hiện tại
        time_t now = time(NULL);
        struct tm *t = localtime(&now);

        char time_str[64];
        strftime(time_str, sizeof(time_str),
                 "%Y-%m-%d %H:%M:%S", t);

        char *ip = inet_ntoa(client_addr.sin_addr);

        // In ra màn hình
        printf("%s %s %d %s %s %.2f\n",
               ip, time_str,
               sv.MSSV, sv.ten,
               sv.ngay_sinh,
               sv.diem_trung_binh);

        // Ghi file
        fprintf(log_file, "%s %s %d %s %s %.2f\n",
                ip, time_str,
                sv.MSSV, sv.ten,
                sv.ngay_sinh,
                sv.diem_trung_binh);

        fflush(log_file);
    }

    fclose(log_file);
    close(client);
    close(listener);
}