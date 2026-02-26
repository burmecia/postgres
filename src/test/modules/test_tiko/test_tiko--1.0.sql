/* src/test/modules/test_tiko/test_tiko--1.0.sql */

-- complain if script is sourced in psql, rather than via CREATE EXTENSION
\echo Use "CREATE EXTENSION test_tiko" to load this file. \quit

CREATE FUNCTION test_s3_basic()
	RETURNS pg_catalog.void STRICT
	AS 'MODULE_PATHNAME' LANGUAGE C;

CREATE FUNCTION test_s3_extended_operations()
	RETURNS pg_catalog.void STRICT
	AS 'MODULE_PATHNAME' LANGUAGE C;