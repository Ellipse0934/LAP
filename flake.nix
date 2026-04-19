{
  description = "C++ Devenv";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
    utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, utils, ...}@inputs:
      utils.lib.eachDefaultSystem (
          system:
              let p = import nixpkgs {inherit system;};
              llvm = p.llvmPackages_latest;
          in {
                devShell = p.mkShell.override { stdenv = p.clangStdenv; } rec {
                    packages = with p; [
                        cmake
                        gtest
                        clang
                        clang-tools
                        gdb
                        llvm.lldb
                        llvm.libstdcxxClang
                        llvm.libllvm
                        llvm.libcxx
                    ];
                    name = "CXX";
                };
    
          }
    );
}
