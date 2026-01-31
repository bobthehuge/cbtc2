#include "m_err.h"

int main(int argc, char **argv)
{
    if (argc != 2)
        m_err(4, "argc mismatch");

    m_log("%s\n", argv[1]);

    return 0;
}
