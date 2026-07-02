# Medical Billing System (C++ / Qt / SQLite)

A simple desktop app: fill out a patient form + list of services rendered,
click "Generate Invoice", and it saves the record to a local database AND
produces a downloadable/shareable invoice file (HTML, openable in any
browser, printable to PDF).

## Project Structure
```
MedicalBillingSystem/
├── CMakeLists.txt
├── README.md
└── src/
    ├── main.cpp              # app entry point
    ├── MainWindow.h/.cpp      # the GUI (form + records table)
    ├── Database.h/.cpp        # SQLite read/write (billing.db)
    └── InvoiceGenerator.h/.cpp# builds the HTML invoice file
```

When you build and run it, it will also create, next to the .exe:
- `billing.db`      — SQLite database storing every patient/invoice
- `Invoices/`        — folder of generated invoice HTML files

Both of these live alongside the executable, so the whole thing (program +
data + generated invoices) stays self-contained on your flash drive.

## 1. Install Prerequisites (do this once, on the machine you'll build on)

1. **Qt 6** (Community/Open Source edition): https://www.qt.io/download-qt-installer
   - During install, make sure to check the "Qt 6.x" desktop component
     for your compiler (MinGW on Windows is easiest if you don't already
     have Visual Studio).
   - Also install **Qt Creator** (it's offered in the same installer) —
     it's the easiest way to open and build this project.
2. **CMake** (3.16+) — usually bundled with the Qt installer, or get it
   separately: https://cmake.org/download/

## 2. Build the Project

### Easiest way — Qt Creator
1. Open Qt Creator.
2. File → Open File or Project → select `CMakeLists.txt` in this folder.
3. Choose your Qt kit when prompted (e.g. "Desktop Qt 6.x MinGW").
4. Click the green "Run" arrow (bottom-left). It will configure, build,
   and launch the app automatically.

### Command line (alternative)
```bash
cd MedicalBillingSystem
mkdir build && cd build
cmake .. -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/mingw_64"   # adjust path to your Qt install
cmake --build .
```
The executable will land in `build/bin/`.

## 3. Run It

Double-click `MedicalBillingSystem.exe` (Windows) inside `build/bin/`.

**To run it from a flash drive:** copy the whole `bin/` folder (the .exe
plus any Qt DLLs next to it — see step 4) onto the drive. Plug it into any
Windows machine with no Qt installed and double-click the .exe — it should
just work if the DLLs are bundled correctly.

## 4. Bundle for the Flash Drive (important — do this before submitting)

A freshly built .exe depends on Qt's DLLs, which won't exist on another
computer. Qt ships a tool to copy them in automatically:

```bash
cd build/bin
windeployqt MedicalBillingSystem.exe
```

(`windeployqt` is in your Qt install's `bin` folder, e.g.
`C:/Qt/6.x.x/mingw_64/bin/`. Run that command from inside `build/bin` so
the DLLs land next to your .exe.)

After this, the `bin/` folder is fully portable — copy the entire folder
to your flash drive. `billing.db` and the `Invoices/` folder will be
created inside it the first time you run the app.

## 5. Testing It

1. **Launch on your own machine first** to confirm it opens with no errors.
2. **Fill out the "New Patient / Invoice" tab:**
   - Enter a patient name, ID, age, gender, contact.
   - Click "Add Service" a couple of times, fill in descriptions, quantity,
     and unit price (e.g. "Consultation", 1, 50.00).
   - Confirm the Total updates as you type.
3. **Click "Generate Invoice."**
   - A confirmation dialog should appear with the saved file path.
   - The invoice should open automatically in your default browser.
   - Try Print → Save as PDF in the browser to confirm the "downloadable"
     requirement works end-to-end.
4. **Check the "Patient Records" tab** — your new invoice should appear
   in the table. Click "Refresh" if it doesn't show immediately.
5. **Close and reopen the app** — confirm the record is still there
   (proves the SQLite database is persisting correctly).
6. **Portability test (do this before submitting):** copy the deployed
   `bin/` folder to an actual flash drive, plug it into a *different*
   computer (ideally one without Qt installed, e.g. a school lab PC),
   and repeat steps 2–5 there. This is the real test of whether your
   submission will work for your grader.

## Notes / Possible Extensions (if you want to go further)
- Add a "Delete Invoice" button on the Records tab.
- Add simple input validation (e.g. age must be numeric).
- Export invoices as real PDFs using Qt's `QPdfWriter` instead of HTML.
- Add a basic login screen if the assignment wants "multi-user."
