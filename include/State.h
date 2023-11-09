#if !defined(STATE)
#define STATE

class State
{
public:
    State() = default;
    virtual ~State() = default;
    
    virtual void handle() = 0;
    virtual void update() = 0;
    virtual void render() = 0;
};


#endif // STATE
