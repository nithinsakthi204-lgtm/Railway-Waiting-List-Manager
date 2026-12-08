# Verification and test cases

C11 compiled with `-Wall -Wextra -Werror`. Browser-model tests executed using Node.js; CLI tested with scripted input.

## Browser model

| Case | Expected result | Result |
|---|---|---|
| 1 | First five bookings confirmed | PASS |
| 2 | Sixth booking queued | PASS |
| 3 | FIFO promotion after cancellation | PASS |
| 4 | Waiting cancellation preserves order | PASS |
| 5 | Cancellation with empty queue frees seat | PASS |
| 6 | Queue overflow rejected | PASS |
| 7 | Invalid booking rejected | PASS |
| 8 | Circular queue wraparound | PASS |
| 9 | Independent date and train inventories | PASS |
| 10 | Serialization restores IDs and queue order | PASS |
| 11 | Unknown/double cancellation rejected | PASS |

## C terminal program

| Case | Expected output | Result |
|---|---|---|
| Booking with free seat | `R1001 confirmed in S1-1.` | PASS |
| Queue promotion | `R1006 (Passenger 5) promoted to S1-1.` | PASS |
| Cancel with empty queue | `Seat S1-1 is now available.` | PASS |
| Unknown ID | `Booking ID not found.` | PASS |
| Overflow | `Waiting list is full. No booking created.` | PASS |
| Waiting cancellation | `WL 2: R1008 Passenger 7` | PASS |
| Invalid menu choice | `Invalid input. Try again.` | PASS |
| Search booking | `R1001 Passenger 0 (25) Confirmed S1-1` | PASS |
| Empty queue | `Waiting list is empty.` | PASS |
| Invalid age/name | `Invalid input. Try again.` | PASS |

All 11 browser-model tests and 10 C tests passed. Model serialization was tested; actual browser-restart persistence on the student’s Mac is not verified.
