/* src/test/modules/test_pico/test_pico--1.0.sql */

-- complain if script is sourced in psql, rather than via CREATE EXTENSION
\echo Use "CREATE EXTENSION test_pico" to load this file. \quit

CREATE FUNCTION test_s3_basic()
	RETURNS pg_catalog.void STRICT
	AS 'MODULE_PATHNAME' LANGUAGE C;

CREATE FUNCTION test_s3_extended_operations()
	RETURNS pg_catalog.void STRICT
	AS 'MODULE_PATHNAME' LANGUAGE C;