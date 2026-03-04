# Smart AI-Powered Student Attendance System with Face Recognition

An advanced C++ console application that manages student attendance and calculates high-risk dropout probabilities based on attendance patterns. This version has been **upgraded to include Face Recognition** using OpenCV for face detection and a PyTorch (LibTorch) FaceNet model for generating face embeddings.

## Features
- **Real-Time Face Recognition Attendance**: Mark attendance simply by looking at your webcam.
- **Student Management**: Add, update, and search for students.
- **Risk Analysis Model**: Automatically predicts failure probability based on attended classes and consecutive absences.
- **Automated Logging**: Saves attendance history with timestamps to `data/attendance.csv`.
- **Admin Dashboard**: Secure panel to configure risk weights and view statistics.
- **Data Persistence**: Uses local CSV and JSON-like `.emb` files. No external databases required.

## Prerequisites

To build and run this project, you will need:
- A C++17 compatible compiler (e.g., MSVC, MinGW g++, Clang).
- [CMake](https://cmake.org/download/) (version 3.10+).
- **OpenCV** (version 4.x recommended).
- **LibTorch** (PyTorch C++ frontend).
- Python 3.x (with `torch` and `facenet-pytorch` installed) to export the PyTorch model.

## Step 1: Export the PyTorch Model

Before running the C++ code, you must export the pretrained FaceNet model into a TorchScript format so that LibTorch can execute it.

1. Open a terminal in the `scripts/` folder.
2. Install dependencies:
   ```bash
   pip install torch torchvision facenet-pytorch
   ```
3. Run the export script:
   ```bash
   python export_facenet.py
   ```
   This will download the VGGFace2-trained InceptionResnetV1 model and save it as `models/facenet.pt`.

## Step 2: Build the Project (CMake)

This project uses CMake to link against OpenCV and LibTorch.

1. Download **OpenCV** and extract it (e.g., to `C:\opencv`).
2. Download **LibTorch** (C++ distribution of PyTorch) and extract it (e.g., to `C:\libtorch`).
3. Open a terminal in the project root folder.
4. Configure the project:
   ```bash
   mkdir build
   cd build
   cmake -DCMAKE_PREFIX_PATH="C:\opencv\build;C:\libtorch" ..
   ```
   *(Note: Adjust the paths above to where you extracted OpenCV and LibTorch).*
5. Build the project:
   ```bash
   cmake --build . --config Release
   ```

## Step 3: Running the System

1. After building, you will find the executable inside the `build/bin/Release/` directory (or just `build/bin/`).
2. **Important:** Ensure you copy `haarcascade_frontalface_default.xml` (from OpenCV sources or online) into the directory where you run the executable, or update the path in `src/main.cpp`.
3. Run the application:
   ```bash
   ./attendance_system.exe
   ```

## How to use Face Recognition

1. **Log In:** The default Admin password is `admin123`.
2. **Add a Student:** Use Option 3 to manually add a student to the database first. Note their ID.
3. **Enroll Face:** Use Option 1. Enter the student ID. The webcam will open. When your face is detected (green box), press `e` to capture and generate the embedding. Press `q` to quit.
4. **Take Attendance:** Use Option 2. The system will load all enrolled embeddings. Step in front of the camera, and it will recognize you and log your attendance automatically, preventing duplicate daily marks. Press `q` to exit camera mode.

## Project Structure

```text
/include                 # Header files for classes
/src                     # C++ source implementations
/data                    # Local storage (attendance, students, config)
  /embeddings            # Subfolder holding 128-d face arrays (.emb)
/models                  # Target directory for facenet.pt
/scripts                 # Python utilities (export_facenet.py)
CMakeLists.txt           # Build configuration
```

## Credits
Author: Ibtasaam Abbasi
Upgraded with PyTorch FaceNet & OpenCV Haarcascades.
