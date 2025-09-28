# trusted storage node
Trusted storage node is TEE-based and is used for off-chain file storage and storage space proof .

## ✨ Features
- 🔒 **Trusted Execution Environment (TEE)** using Intel SGX enclaves.
- 🗄️ **Secure data storage**: encrypts and seals data before writing to untrusted storage.
- 🔑 **Key management**: enclave-managed sealing keys, bound to CPU/platform.
- 📜 **Access control**: only authorized enclave code can read sealed data.
- 💾 **Proof of Storage**: enclaves can generate and verify cryptographic proofs that the storage space is indeed as large as stated.

## 🏗️ Architecture
- **/src/app**: Interacts with users and passes requests to enclave 
- **/src/enclave**: Trusted logic running in Intel SGX enclaves

## ⚙️ Requirements
- Intel SGX enabled CPU and BIOS
- Intel SGX SDK (≥ 2.x)
- Intel SGX Driver
- CMake ≥ 3.10
- GCC ≥ 7 / Clang ≥ 7 (Linux) or Visual Studio (Windows)

