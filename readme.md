# POSIX Message Queue Based Task Distributor

## 📌 Introduction

This project implements a _Producer-Consumer system_ using _POSIX message queues_ in C on Ubuntu 24.04.

- The _Producer_ generates arithmetic and string manipulation tasks.
- Multiple _Workers_ consume these tasks in parallel and execute them.

---

## ⚙ Features

- Arithmetic operations: add, sub, mul
- String operations: reverse, toupper
- Parallel processing with multiple workers
- Graceful termination using exit command

---

## 📂 Files

- producer.c → Producer code
- worker.c → Worker code
- common.h → Shared constants
- Makefile → Build automation
- run_demo.sh → Script to run system
- Final_Report.pdf → Detailed project report
- screenshots/ → Output snapshots

---

## 🚀 How to Run

```bash
git clone https://github.com/aishwaryagowda272/Posix-Cube.git
cd posix_queue_project
chmod +x run_demo.sh
./run_demo.sh
```
"# Posix-Cube" 
