# Bank Queue Management System

A console-based **Bank Queue Management System** implemented in C++ using custom **Linked List** data structures. The system efficiently handles customer tracking, priority scheduling for VIPs, and keeps a complete logs dashboard for analytics.

## 🚀 Features

*   **Priority Scheduling:** Dynamically places VIP/Priority customers at the front of the queue.
*   **Customer Tracking:** Easily add, search, or remove/cancel a customer using unique Token IDs.
*   **Real-time Statistics:** A built-in dashboard tracking total arrived vs. served metrics for both regular and VIP customers.
*   **Service History:** Maintains a dedicated history log of all served customers.
*   **Wait Time Simulation:** Calculates basic waiting periods upon service delivery.

## 🛠️ Data Structures Used

*   **Singly Linked List (`Node`):** To maintain the active customer queue without fixed size limitations.
*   **History List (`ServedNode`):** A separate sequential list to preserve details of completed sessions.

## 💻 How to Run

1. Clone the repository:
```bash
   git clone [https://github.com/your-username/your-repo-name.git](https://github.com/your-username/your-repo-name.git)