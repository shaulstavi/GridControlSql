# Win32 Data Grid (C++)

A data grid written from scratch in C++ with the plain Win32 API — no MFC,
no grid control. The grid is painted directly in the window, like the
Microsoft Access datasheet, and stays fast with large tables.

## Features

- Custom drawing of cells, headers and caret, using GDI and Uniscribe for text
- In-place cell editing with full keyboard and mouse handling
- Data loaded from SQL Server through ADO, one page (200 rows) at a time
- Vertical scrolling through the whole table with page-by-page loading
- Edits are written back to the database when you move to another row
- Support for a lookup (combo box) column bound to a second table

## Requirements

- Windows
- Visual Studio 2026 (or 2022) with **Desktop development with C++**
- SQL Server (Express is fine) and SQL Server Management Studio

## Setup

1. Open `CreateGridDB.sql` in SSMS and run it. It creates the `GridDB`
   database with the `PhoneNumberList` and `LookupTable` tables and fills
   them with sample data.
2. Copy `GridControlSql.ini.example` to `GridControlSql.ini` and set
   `Server` to your SQL Server instance name (default `.\SQLEXPRESS`).
3. Open `GridControlSql.sln` in Visual Studio and press **F5**.

## Run without building

Download the zip from the **Releases** page. It contains `GridControlSql.exe`,
`GridControlSql.ini` and `CreateGridDB.sql`. Run the SQL script once, set your
server name in the `.ini` file (keep it next to the `.exe`), and run the `.exe`.
No other DLLs or runtimes are needed: ADO and the SQL Server OLE DB driver
are part of Windows, and the C++ runtime is built into the `.exe`.

## License

Copyright (c) 2026 Shaul Stavi. All rights reserved.
This code is published for viewing only — see [LICENSE](LICENSE).
