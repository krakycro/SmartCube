import sys

def main():
    print("Hello, Python!")
    python_version = f"{sys.version_info.major}.{sys.version_info.minor}.{sys.version_info.micro}"
    print(f"Python version: {python_version}")


if __name__ == "__main__":
    main()
