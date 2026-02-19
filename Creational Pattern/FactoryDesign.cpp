#include <bits/stdc++.h>
using namespace std;

class Notification
{
public:
    virtual void send(const string &message) = 0;
    virtual ~Notification() {}
};
// 🧱 Step 2 — Concrete Products
class SMSNotification : public Notification
{
public:
    void send(const string &message) override
    {
        cout << "Sending SMS: " << message << endl;
    }
};

class EmailNotification : public Notification
{
public:
    void send(const string &message) override
    {
        cout << "Sending Email: " << message << endl;
    }
};

class PushNotification : public Notification
{
public:
    void send(const string &message) override
    {
        cout << "Sending Push Notification: " << message << endl;
    }
};
// 🏭 Step 3 — Abstract Factory (Creator)
class NotificationFactory
{
public:
    virtual Notification *createNotification() = 0;
    virtual ~NotificationFactory() {}
};
// 🏭 Step 4 — Concrete Factories
class SMSFactory : public NotificationFactory
{
public:
    Notification *createNotification() override
    {
        return new SMSNotification();
    }
};

class EmailFactory : public NotificationFactory
{
public:
    Notification *createNotification() override
    {
        return new EmailNotification();
    }
};

class PushFactory : public NotificationFactory
{
public:
    Notification *createNotification() override
    {
        return new PushNotification();
    }
};
// 🚀 Step 5 — Usage
int main()
{
    NotificationFactory *factory = new EmailFactory();
    Notification *notification = factory->createNotification();

    notification->send("Hello Sanjay!");

    delete notification;
    delete factory;
}