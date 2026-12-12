#ifndef UI_H
#define UI_H

struct WindowNode {
	struct WindowNode* parent;
	WINDOW* window;
	struct WindowNode* next;
};


#endif /* UI_H */