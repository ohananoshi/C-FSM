## C-FSM
### Finite State Machine C utilitary

### Macros
- ### gen_state_map
```C
//Generates a enum with states ids

#define gen_state_map(name, ...) \
    typedef enum name { __VA_ARGS__ } name
```

### Types
- ### state_fn_t
```C
//Function that represents the state behavior

int8_t (*state_fn_t)(uint16_t* current_state, void* buff):
```

- ### state_t
```C
//Struct that represents a state

Elements:
    state_fn_t state_fn: State behavior
    uint8_t state_id   : Id to represent the state position in state array 
```

- ### fsm_t
```C
//Struct that represents a fsm

Elements:
    state_t* states : A dynamically allocated array to each state
    void* buff_data : fsm internal buffer
    uint8_t state_count : fsm states count
    uint8_t state : fsm current state
    int8_t stop_code : code to brake loop and exit fsm
    state_fn_t state_handler_fn : A function to state handling
        uint8_t* state : fsm state
        state_t* states: fsm states array
        void* buff     : fsm internal buffer
    
```

### Functions

- ### add_states
```C
void add_states(fsm_t* fsm, uint8_t arg_count,...)

va_arg : state_fn_t
```

- ### run_fsm
```C
run_fsm(fsm_t* fsm, uint8_t start_state)
```