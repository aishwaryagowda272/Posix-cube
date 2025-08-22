#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mqueue.h>
#include <unistd.h>
#include <ctype.h>
#include "common.h"

void process_task(const char *task)
{
      char op[16], arg1[128], arg2[128];

      if (sscanf(task, "%s %s %s", op, arg1, arg2) >= 1)
      {
            if (strcmp(op, "add") == 0)
            {
                  printf("Result: %d\n", atoi(arg1) + atoi(arg2));
            }
            else if (strcmp(op, "sub") == 0)
            {
                  printf("Result: %d\n", atoi(arg1) - atoi(arg2));
            }
            else if (strcmp(op, "mul") == 0)
            {
                  printf("Result: %d\n", atoi(arg1) * atoi(arg2));
            }
            else if (strcmp(op, "reverse") == 0)
            {
                  for (int i = strlen(arg1) - 1; i >= 0; i--)
                        putchar(arg1[i]);
                  printf("\n");
            }
            else if (strcmp(op, "toupper") == 0)
            {
                  for (int i = 0; i < strlen(arg1); i++)
                        putchar(toupper(arg1[i]));
                  printf("\n");
            }
            else if (strcmp(op, "exit") == 0)
            {
                  printf("Worker %d exiting...\n", getpid());
                  exit(0);
            }
            else
            {
                  printf("Unknown command: %s\n", task);
            }
      }
}

int main()
{
      mqd_t mq;
      char buffer[MAX_MSG_SIZE];

      mq = mq_open(MQ_NAME, O_RDONLY);
      if (mq == -1)
      {
            perror("mq_open");
            exit(1);
      }

      printf("Worker %d started...\n", getpid());

      while (1)
      {
            ssize_t bytes_read = mq_receive(mq, buffer, MAX_MSG_SIZE, NULL);
            if (bytes_read >= 0)
            {
                  buffer[bytes_read] = '\0';
                  printf("Worker %d received task: %s\n", getpid(), buffer);
                  process_task(buffer);
            }
            else
            {
                  perror("mq_receive");
            }
      }

      mq_close(mq);
      return 0;
}