#ifndef HOST_CONFIG_H
#define HOST_CONFIG_H

#include <QString>

struct HostConfig {
    int port = 45454;
    QString hostRolePref;
    QString starterRolePref;
    int timePerMoveSec = 0;
};

#endif
