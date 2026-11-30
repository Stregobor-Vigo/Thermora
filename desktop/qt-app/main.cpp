#include "src/bootstrap/ApplicationBootstrap.h"

int main(int argc, char *argv[])
{
    ApplicationBootstrap bootstrap;
    return bootstrap.run(argc, argv);
}