#ifndef C_FSM_HEADER
#define C_FSM_HEADER

#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>

#define gen_state_map(name, ...) \
    typedef enum name { __VA_ARGS__ } name

typedef int8_t (*state_fn_t)(uint8_t* current_state, void* buff);

typedef struct state_t{
    state_fn_t state_fn;
    uint8_t state_id;
}state_t;

typedef struct fsm_t{
    state_t* states;
    int8_t (*state_handler_fn)(uint8_t* state, state_t* states, void* buff);
    void* buff_data;
    uint8_t state_count;
    uint8_t state;
    int8_t stop_code;
}fsm_t;

void add_states(fsm_t* fsm, uint8_t arg_count,...){
    if(fsm->state_count == 0){
        fsm->state_count = arg_count;
        fsm->states = (state_t*)calloc(fsm->state_count, sizeof(state_t));

        va_list args;
        va_start(args, arg_count);

        for(uint8_t i = 0; i < arg_count; i++){
            fsm->states[i].state_fn = va_arg(args, state_fn_t);
            fsm->states[i].state_id = i;
        }

        va_end(args);
        return;
    }

    fsm->states = (state_t*)realloc(fsm->states, (fsm->state_count + arg_count)*sizeof(state_t));
    
    va_list args;
    va_start(args, arg_count);

    for(uint8_t i = fsm->state_count; i < fsm->state_count + arg_count; i++){
        fsm->states[i].state_fn = va_arg(args, state_fn_t);
        fsm->states[i].state_id = i;
    }

    fsm->state_count += arg_count;
    
};

int8_t run_fsm(fsm_t* fsm, uint8_t start_state){
    fsm->state = start_state;
    int8_t retcode = 0;

    while((retcode = (*fsm->state_handler_fn)(&(fsm->state), fsm->states,fsm->buff_data)) != fsm->stop_code);

    return retcode;
}

#endif //end of C_FSM_HEADER