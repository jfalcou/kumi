#!/usr/bin/env python3
##======================================================================================================================
##  KUMI - Compact C++20 Tuple Toolbox
##  Copyright : KUMI Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
"""Compile a benchmark unit and write its user CPU time and peak memory next to the object, for collect.py.

    measure.py <compiler> <arguments>... -o <object> ...
"""
import os
import sys


def main():
    command = sys.argv[1:]
    output = command[command.index("-o") + 1] + ".time"
    if os.path.exists(output):
        os.remove(output)  # NOSONAR - the build passes the paths of its own tree

    pid = os.posix_spawnp(command[0], command, os.environ)
    _, status, usage = os.wait4(pid, 0)
    code = os.waitstatus_to_exitcode(status)
    if code == 0:
        with open(output, "w") as f:  # NOSONAR - the build passes the paths of its own tree
            f.write(f"{round(usage.ru_utime * 1e6)} {usage.ru_maxrss}\n")
    return code if code >= 0 else 128 - code


if __name__ == "__main__":
    sys.exit(main())
