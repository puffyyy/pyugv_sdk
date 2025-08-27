from setuptools import setup, Extension
from pybind11 import get_cmake_dir
from setuptools.command.build_ext import build_ext

ext_modules = [
    Extension(
        "pyugv_sdk",
        ["src/pyugv_sdk.cpp"],  # Your C++ source file
        include_dirs=[get_cmake_dir()],
        libraries=[],
        language="c++",
    ),
]

setup(
    name="pyugv_sdk",
    ext_modules=ext_modules,
    cmdclass={"build_ext": build_ext},
)
