int is_occupied(int pos);
void piece_lock(unsigned char color);
void clear_completed_rows();

extern int lines_cleared;
extern int level;
int current_gravity_ticks();
void reset_difficulty();
