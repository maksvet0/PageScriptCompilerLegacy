#pragma once

namespace ps::Compiler::lexer::tokens {
    /*
     * DTokenType is a type field of DToken structure
     */
    enum class EType {
        /*
         * INTEGER is type of non-empty DToken structure
         * - Only for designation natural numbers
         * - Limit depends on type (Byte8 or Short16 or Int32 or Long64)
         * - Example: 3, 511, 20
         */
        LIT_INTEGER,

        /*
        * DOUBLE64 is type of non-empty DToken structure
        * - Only for rational numbers
        * - Limit from 1,7E-308 to 1,7E+308
        * - Example: 210.0, 323.222, 0.13
        */
        LIT_DOUBLE64,

        /*
        * TEXT is type of non-empty DToken structure
        * - Only for texts
        * - Limit depends on type ([]Char8, ps.Data.Array<Char8>, ps.Data.Text)
        * - Example: "Foo", "Bar Baz", "QUIZ"
        */
        LIT_TEXT,

        /*
        * TEXT is type of non-empty DToken structure
        * - Only for identifiers
        * - Limit is maximum 2^64 chars
        * - Example: some_id, foo, bar8123
        */
        LIT_IDENTIFIER,

        KS_LEFT_ROUND_BRACKET,
        KS_RIGHT_ROUND_BRACKET,
        KS_RIGHT_ARROW,
        KS_COLON,
        KS_COMMA,
        KS_INDENT,
        KS_NEWLINE,
        KS_POWER,
        KS_EQUAL,
        KS_DOLLAR,
        KS_DOT,

        KW_PUBLIC,
        KW_PRIVATE,
        KW_FAMILY,
        KW_RETURN,
        KW_DELETE,

        ERROR,
    };
}