// A variable that all the objects share.
//
// unsupported: 6 clases con métodos

struct Ticket {
    static int last;
    int number;
};

int Ticket::last = 10;

int main() {
    Ticket ticket = {++Ticket::last};
    return ticket.number;
}
