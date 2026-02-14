SHOW data_directory;

SELECT pg_config();

SELECT name, setting FROM pg_settings 
WHERE name LIKE 'log%' or name IN ('dynamic_library_path', 'shared_preload_libraries', 'libdir')
ORDER BY name;

SELECT extname, extversion, extnamespace::regnamespace 
FROM pg_extension;

CREATE TEMP TABLE libdir(line text);
COPY libdir FROM PROGRAM 'pg_config --pkglibdir';
SELECT line AS libdir_realpath FROM libdir;

CREATE EXTENSION test_pico;

-- Test basic S3 storage manager functionality
SELECT test_s3_basic();

-- Test extended S3 storage manager functionality
SELECT test_s3_extended_operations();

CREATE TABLE test_s3_table (
    id SERIAL PRIMARY KEY,
    data TEXT
);

-- Insert sample data
INSERT INTO test_s3_table (data) VALUES ('Sample data 1'), ('Sample data 2'), ('Sample data 3');
-- Query the sample data
SELECT * FROM test_s3_table ORDER BY id;

-- Output a success message
SELECT 'S3 storage manager tests completed successfully' AS result;