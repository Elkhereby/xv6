
#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "kernel/fs.h"
#include "user/user.h"

static char buf[BSIZE];

static void
run(int n, int trunc)
{
  int i, fd;

  fd = open("t.file", O_CREATE | O_WRONLY);
  if(fd < 0){
    printf("trunctest: open failed\n");
    exit(1);
  }
  for(i = 0; i < n; i++){
    if(write(fd, buf, BSIZE) != BSIZE){
      printf("trunctest: write failed at block %d of %d\n", i, n);
      exit(1);
    }
  }
  close(fd);

  if(trunc)
    close(open("t.file", O_WRONLY | O_TRUNC));
  unlink("t.file");
  printf("%d blocks, %s: ok\n", n, trunc ? "truncate" : "unlink");
}

int
main(int argc, char **argv)
{
  // direct, singly-indirect and doubly-indirect edges
  int sizes[] = {1, 11, 12, 267, 268, 523, 524, 3000};
  int i;

  for(i = 0; i < sizeof(sizes)/sizeof(sizes[0]); i++){
    run(sizes[i], 0);
    run(sizes[i], 1);
  }
  if(argc > 1)
    run(65803, 0);

  printf("trunctest done\n");
  exit(0);
}