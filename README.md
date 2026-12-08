# Railway Waiting-List Manager (Project 48)
Academic offline railway reservation simulator using arrays and a manually implemented circular FIFO queue.

## Run the complete graphical app
Open `index.html` in Safari, Chrome or Firefox. Search for Bengaluru → Chennai (or another listed route), select a train/date, enter passenger details, and book. The ticket screen shows a demo booking ID. Use My Bookings or PNR Lookup to inspect and cancel reservations. Queue Manager shows confirmed seats, waiting order, front/rear/count, demo bookings and self-tests. Each train/date has 5 seats and 10 waiting slots. The browser uses localStorage when available; file-URL storage behavior depends on browser. For reliable local origin, optionally run `python3 -m http.server 8000` in this folder and open http://localhost:8000.

## Run the required menu-driven C program
```sh
cc -std=c11 -Wall -Wextra main.c -o railway
./railway
```
The C version simulates one service, uses numeric booking IDs starting at 1001, and stores data in memory. Select options 1–7 to book, cancel, display confirmed, display waiting, search, check availability and exit.

## Data structure
A fixed-size circular queue with front, rear (next insertion) and count supports enqueue/dequeue in O(1). Waiting cancellation rotates the queue, retaining FIFO order. Confirmed seats are stored in an array. A cancellation promotes the oldest waiting booking into the vacant seat. Search/cancel costs O(S+W) in C; the browser uses an ID map and per-service arrays/queues. No external libraries are required.

## Tests
See `test_cases.md`. 11 browser-model and 10 terminal tests passed. Actual persistence on the student's Mac must be verified there.

## Limitations
All train names, schedules, fares and booking IDs are demonstration data. No real reservations, payment, authentication or backend. Browser data is local to its storage origin; C data resets on exit.

## Submission
Project 48, Alliance University. Student: Nithin Sakthivel. Roll number: 2023BCSE07AED074.
Repository: https://github.com/nithinsakthi204-lgtm/Railway-Waiting-List-Manager
