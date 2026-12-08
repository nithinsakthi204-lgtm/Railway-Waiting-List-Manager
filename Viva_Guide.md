# Viva quick guide
- Why queue? Waiting passengers are served in order of arrival (FIFO).
- Enqueue inserts at rear, then rear = (rear + 1) % capacity; increment count.
- Dequeue removes front, then front = (front + 1) % capacity; decrement count.
- Empty: count == 0. Full: count == capacity. Count distinguishes equal front/rear in both cases.
- Cancelling a confirmed booking frees a seat and dequeues the oldest waiting passenger into it.
- Cancelling a waiting passenger rotates the original queue count, re-enqueueing everyone except the cancelled booking; order is preserved.
- Enqueue/dequeue O(1), arbitrary queue removal O(W); C search O(S+W). Space O(S+W) per service, plus browser booking history.
- Demo: load five confirmed and three waiting passengers; cancel the first confirmed passenger and show that the first waiting passenger takes the vacant seat. Explain front and rear before and after.
- Browser and C versions demonstrate the same FIFO principle. Browser supports multiple journeys and local storage; C supports one journey in memory.
