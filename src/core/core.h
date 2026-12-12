#ifndef CORE_H
#define CORE_H

typedef void (*updatecb)(struct Payload*);
typedef void (*inputcb)(int key, struct Payload*);
typedef void (*drawcb)(struct Payload*);
typedef void (*terminatecb)(struct Payload*);

bool isWorking ( void );
updatecb getUpdate( void );
inputcb getInput( void );
drawcb getDraw ( void );
terminatecb getTerminate ( void );

#endif /* CORE_H */