"""Locate the CMake shared library and run POSIX integration tests in CI."""
import os
from pathlib import Path
import subprocess
import sys
suffix='.dylib' if sys.platform=='darwin' else '.so'
library=Path('build')/('libentropybridge'+suffix)
subprocess.run([sys.executable,'-m','unittest','discover','-s','tests','-v'],
    env={**os.environ,'EB_TEST_LIBRARY':str(library.resolve())},check=True)
