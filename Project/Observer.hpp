#ifndef OBSERVER_H
#define OBSERVER_H

class Observer
{
private:
    /* data */
public:
    Observer(/* args */);
    virtual void listen(void *) = 0;
    ~Observer();
};

#endif