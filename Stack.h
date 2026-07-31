//---------------------------------------------------------------------------

#ifndef StackH
#define StackH
//---------------------------------------------------------------------------
#endif


const int MAX_SIZE = 100;

class Stack
{
private:
    StackElemType data[MAX_SIZE];
    int top;

public:
    Stack()
    {
        top = -1;
    }

    void push(StackElemType value)
    {
		if (top < MAX_SIZE - 1)
		{
            top++;
            data[top] = value;
        }
    }

    StackElemType pop()
	{
		if (!isEmpty())
			return data[top--];
    }

    StackElemType peek() const
    {
		if (!isEmpty())
			return data[top];
	}

    bool isEmpty() const
    {
        return top == -1;
    }

    int size() const
    {
        return top + 1;
	}
};

