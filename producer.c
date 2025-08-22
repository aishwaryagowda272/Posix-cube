#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mqueue.h>
#include <fcntl.h>
#include <sys/stat.h>
#include "common.h"

int main()
{
      mqd_t mq;
      struct mq_attr attr;

      attr.mq_flags = 0;
      attr.mq_maxmsg = 10;
      attr.mq_msgsize = MAX_SIZE;
      attr.mq_curmsgs = 0;

      mq = mq_open(MQ_NAME, O_CREAT | O_WRONLY, 0644, &attr);
      if (mq == -1)
      {
            perror("mq_open");
            exit(1);
      }

      // 25 test cases (arithmetic + string + edge cases)
      char *tasks[] = {
          "add 2 3",
          "sub 10 4",
          "mul 3 7",
          "reverse hello",
          "toupper hello",
          "add -5 10",
          "sub 0 10",
          "mul -3 -3",
          "reverse internship",
          "toupper sasken",
          "add 100 200",
          "sub 500 123",
          "mul 12 12",
          "reverse world",
          "toupper linux",
          "add 0 0",
          "reverse ThisIsALongStringToReverse",
          "toupper makeMeUpperCaseNow",
          "mul 25 4",
          "sub 42 42",
          "add 999 1",
          "reverse posix",
          "toupper queue",
          "mul 15 0",
          "add -100 -200",
          "exit",
          "exit",
          "exit"};

      int num_tasks = sizeof(tasks) / sizeof(tasks[0]);

      for (int i = 0; i < num_tasks; i++)
      {
            if (mq_send(mq, tasks[i], strlen(tasks[i]) + 1, 0) == -1)
            {
                  perror("mq_send");
            }
            else
            {
                  printf("Sent: %s\n", tasks[i]);
            }
      }

      mq_close(mq);
      return 0;
}