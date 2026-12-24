#ifndef FACTORY_H
#define FACTORY_H

#define FACTORY(CLASS, PARAMS, ARGS)                                                        \
    struct CLASS##Factory {                                                                        \
        static void* create PARAMS { return new CLASS ARGS; }                                      \
    };
    
#endif  // FACTORY_H
