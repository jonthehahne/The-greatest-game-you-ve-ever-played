enum PieceType {
    T,
    I,
    O,
    J,
    L,
    Z,
    S
};

struct Piece {
    enum PieceType piece;
    unsigned char color;
    int cell[4];
    int local_x[4];
    int local_y[4];
    int x_pos;
    int y_pos;
};

extern struct Piece active_piece;

void to_local();
void from_local();
