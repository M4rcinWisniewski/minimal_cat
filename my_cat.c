#include <fcntl.h>
#include <stddef.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  if (argc < 2)
    return 1;
  // return files intiger needed to access the file; opened in read-only mode
  int fd = open(argv[1], O_RDONLY);
  if (fd < 0) {
    perror("open");
    return 1;
  }

  char buffer[4096];
  ssize_t bytes_read;
  while ((bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
    write(1, buffer, bytes_read);
  }
  if (bytes_read < 0) {
    perror("read");
  }
  close(fd);
  return 0;
}
