#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mqueue.h>
#include <fcntl.h>
#include <unistd.h>
#include "common.h"

int main()
{
      mqd_t mq;
      struct mq_attr attr = {
          .mq_flags = 0,
          .mq_maxmsg = MAX_TASKS,
          .mq_msgsize = MAX_MSG_SIZE,
          .mq_curmsgs = 0};

      mq_unlink(MQ_NAME);
      mq = mq_open(MQ_NAME, O_CREAT | O_WRONLY, 0644, &attr);
      if (mq == -1)
      {
            perror("mq_open");
            exit(1);
      }

      char *tasks[] = {
          "add 2 3", "sub 10 4", "mul 3 7",
          "reverse hello", "toupper hello",
          "exit", "exit", "exit"};

      for (int i = 0; i < sizeof(tasks) / sizeof(tasks[0]); i++)
      {
            if (mq_send(mq, tasks[i], strlen(tasks[i]) + 1, 0) == -1)
            {
                  perror("mq_send");
            }
            else
            {
                  printf("Sent: %s\n", tasks[i]);
            }
            sleep(1);
      }

      mq_close(mq);
      return 0;
}