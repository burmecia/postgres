-- Diagnostic queries whose output is inherently machine-specific (absolute
-- paths, timezone, build flags) are normalized so the expected output is
-- stable across platforms.
SELECT current_setting('data_directory') IS NOT NULL AS data_directory_set;

SELECT count(*) > 0 AS pg_config_rows FROM pg_config();

SELECT name, setting FROM pg_settings 
WHERE name IN ('dynamic_library_path', 'shared_preload_libraries', 'shared_buffers')
ORDER BY name;

SELECT extname, extversion, extnamespace::regnamespace 
FROM pg_extension;

CREATE TEMP TABLE libdir(line text);
COPY libdir FROM PROGRAM 'pg_config --pkglibdir';
SELECT count(*) = 1 AS libdir_found FROM libdir;

CREATE EXTENSION test_tiko;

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

-- Flush all dirty buffers to storage via checkpoint so we can
-- observe the async S3 IO path (s3_writev) in the server log.
CHECKPOINT;

-- With shared_buffers=128kB (16 buffers), writing ~200kB to a junk table
-- will evict test_s3_table's pages from shared buffers, forcing the next
-- SELECT to go through s3_readv.
CREATE TABLE junk_evict (payload text);
INSERT INTO junk_evict SELECT repeat('x', 500) FROM generate_series(1, 400);
CHECKPOINT;

-- Read back test_s3_table — its pages should have been evicted, exercising s3_readv.
SELECT * FROM test_s3_table ORDER BY id;

-- Output a success message
SELECT 'S3 storage manager tests completed successfully' AS result;