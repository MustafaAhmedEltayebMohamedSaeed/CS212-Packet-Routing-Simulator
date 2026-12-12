# Packet Routing Simulator

CS212 Data Structures project (project idea number 88).

Our program simulates a small network. You add routers, connect them with links, create packets and then move each packet from router to router until it reaches its destination. You can also undo the last move.

## Data structures we used

- Mohamed did the Stack: an array of 20 hops. Every time a packet moves we push the hop (packet id, from, to). Option 9 (rollback) pops the last hop and returns the packet to the router it came from.
- Omar did the Queue: a circular array of 10 packet ids. These are the packets waiting to be forwarded. Option 8 always takes the packet at the front.
- Mustafa did the Linked list: the routers are stored in a linked list, and every router has another linked list for its neighbors.
- Khaled Mohamed did the BST: all packets are saved in a binary search tree by packet id, so we can search, delete and print them (inorder, preorder, postorder).
- Mustafa did the Sorting: bubble sort to sort the routers by name (option 6).
- Khaled Mohamed did the Searching: BST search for packets and linear search in the linked list for routers.

## Running the program.

You need any C++ compiler (g++, or any compiler like CLion, Visual Studio). No extra libraries are needed.


make a new console project, put PacketRoutingSimulator.cpp in it then buld and run.

===============- Menu ==========

 1. Add router                 10. Show hop history
 2. Remove router              11. Show queue
 3. Switch router UP/DOWN      12. Search packet
 4. Display routers            13. Delete packet
 5. Search router              14. Display packets
 6. Sort routers by name       15. System summary
 7. Create packet              16. Load demo data
 8. Forward next packet        17. Update packet destination
 9. Rollback last hop          18. Add link
                               19. Remove link
                                0. Exit


==-To Try

## How to try it quickly

Choose 16 to load demo data (5 routers and 3 packets). Use 8 to forward the packet at the front of the queue and 9 to undo the last move. Option 10 shows the hop history and 14 prints all packets.

The next router must be a neighbor and UP. Type 0 to drop the packet. A packet is delivered when it reaches its destination, and dropped when its ttl becomes 0.
## Error handling

- Router or packet that does not exist show (not found).
- Forward or rollback when the queue or stack is empty shows a message.
- If the queue is full you can't create a new packet.
- If the stack is full the oldest hop is deleted.
- You can't delete a packet that is still in the queue, and you can't remove a router if a waiting packet is at it or going to it.

## Big-O

- Stack push / pop: O(1)
- Queue enqueue / dequeue: O(1)
- Search, add or delete a router (linked list): O(n)
- Bubble sort: O(n^2)
- BST insert / search / delete: O(log n) on average, O(n) in the worst case
- Printing the BST: O(n)

## Limitations

- The queue and the stack have a fixed size . Only 10 packets can wait at the same time, and only the last 20 hops can be rolled back.
- The BST is not balanced. If the packet ids are in order (101, 102, 103...)
  the tree becomes like a linked list and searching becomes O(n).
  An AVL tree would fix this.

## Team

| Name                 | ID        |  Work            |
|----------------------|-----------|------------------|
| Mohamed mostafa amin | 200081722 | Stack            |
| Omar mohamed ali     | 200083705 | Queue            |
| Khaled Mohamed Attia | 200081762 | BST              |
| Mustafa Ahmed Eltayeb| 200086151 | Linked List      |
| Khaled Alaa Eldin    | 200082156 | Menu Lists       |
| Momin khaled ali     | 200087179 | Test & Revision  |

Section: 7200 ,7201
