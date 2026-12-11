-- Copyright (c) 2026 Shaul Stavi. All rights reserved. See LICENSE.
-- CreateGridDB.sql
-- Creates the sample database used by GridControlSql (Win32 grid demo)
-- and fills it with made-up sample data.
-- Run in SQL Server Management Studio (SSMS) on your SQL Server instance.

IF DB_ID(N'GridDB') IS NULL
    CREATE DATABASE GridDB;
GO

USE GridDB;
GO

-- Lookup table (used by the combo-box column)
IF OBJECT_ID(N'dbo.LookupTable', N'U') IS NULL
CREATE TABLE dbo.LookupTable (
    LookupId    INT           NOT NULL PRIMARY KEY,
    LookupName  NVARCHAR(50)  NULL
);
GO

-- Main table shown in the grid
IF OBJECT_ID(N'dbo.PhoneNumberList', N'U') IS NULL
CREATE TABLE dbo.PhoneNumberList (
    Id       INT IDENTITY(1,1) NOT NULL PRIMARY KEY,
    Text1    NVARCHAR(50)  NULL,
    Text2    NVARCHAR(50)  NULL,
    Number1  INT           NULL,   -- refers to LookupTable.LookupId
    Number2  INT           NULL
);
GO

-- Sample lookup rows
IF NOT EXISTS (SELECT 1 FROM dbo.LookupTable)
INSERT INTO dbo.LookupTable (LookupId, LookupName) VALUES
 (1, N'Alice Morgan'),
 (2, N'Ben Carter'),
 (3, N'Chloe Davis'),
 (4, N'Daniel Evans'),
 (5, N'Emma Foster'),
 (6, N'Frank Green'),
 (7, N'Grace Hill'),
 (8, N'Henry Irwin');
GO

-- Sample grid rows: 20 streets x 15 cities = 300 rows
-- (more than one page of 200 rows, so scrolling and paging can be tested)
IF NOT EXISTS (SELECT 1 FROM dbo.PhoneNumberList)
BEGIN
    ;WITH Streets AS (
        SELECT s, ROW_NUMBER() OVER (ORDER BY s) AS sn FROM (VALUES
         (N'Oak Street'), (N'Maple Avenue'), (N'Pine Road'), (N'Cedar Lane'),
         (N'Elm Street'), (N'Birch Drive'), (N'Willow Way'), (N'Lake Road'),
         (N'Hill Street'), (N'Park Avenue'), (N'River Road'), (N'Main Street'),
         (N'Church Street'), (N'Mill Lane'), (N'School Road'), (N'Forest Drive'),
         (N'Garden Street'), (N'Spring Lane'), (N'Valley Road'), (N'Sunset Avenue')
        ) v(s)
    ),
    Cities AS (
        SELECT c, ROW_NUMBER() OVER (ORDER BY c) AS cn FROM (VALUES
         (N'Springfield'), (N'Riverside'), (N'Fairview'), (N'Greenville'),
         (N'Franklin'), (N'Clinton'), (N'Madison'), (N'Georgetown'),
         (N'Salem'), (N'Arlington'), (N'Ashland'), (N'Dover'),
         (N'Milford'), (N'Oxford'), (N'Bristol')
        ) v(c)
    )
    INSERT INTO dbo.PhoneNumberList (Text1, Text2, Number1, Number2)
    SELECT CAST((s.sn * 7 + c.cn * 13) % 200 + 1 AS NVARCHAR(10)) + N' ' + s.s,
           c.c,
           (s.sn + c.cn) % 8 + 1,
           (s.sn * c.cn) % 25 + 1
    FROM Streets s CROSS JOIN Cities c
    ORDER BY c.cn, s.sn;
END
GO

SELECT COUNT(*) AS LookupRows FROM dbo.LookupTable;
SELECT COUNT(*) AS GridRows   FROM dbo.PhoneNumberList;
GO
