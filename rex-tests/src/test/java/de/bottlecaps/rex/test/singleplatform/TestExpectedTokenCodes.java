package de.bottlecaps.rex.test.singleplatform;

import static org.junit.jupiter.api.Assertions.assertEquals;

import org.junit.jupiter.api.Test;

import de.bottlecaps.rex.test.base.Pass;
import de.bottlecaps.rex.test.base.RExRunner;

/**
 * Tests for the token codes API of generated Java parsers, that
 * complements the one based on token names:
 * getExpectedTokenCodes(ParseException) and getTokenSetCodes(int).
 */
public class TestExpectedTokenCodes extends RExRunner
{
  private static NamedFile grammar()
  {
    return new NamedFile(
      "Expected.ebnf",
      "S ::= A ( B | C ) EOF",
      "<?TOKENS?>",
      "A ::= 'a'",
      "B ::= 'b'",
      "C ::= 'c'",
      "EOF ::= $");
  }

  private static NamedFile driver()
  {
    return new NamedFile(
      "Check.java",
      "public class Check",
      "{",
      "  public static void main(String[] args)",
      "  {",
      "    Expected.EventHandler handler = new Expected.EventHandler()",
      "    {",
      "      public void reset(CharSequence string) {}",
      "      public void startNonterminal(int id, int begin) {}",
      "      public void endNonterminal(int id, int end) {}",
      "      public void terminal(int id, int begin, int end) {}",
      "      public void whitespace(int begin, int end) {}",
      "    };",
      "    try",
      "    {",
      "      new Expected(args[0], handler).parse_S();",
      "      System.out.println(\"no error\");",
      "    }",
      "    catch (Expected.ParseException e)",
      "    {",
      "      java.util.List<String> names = new java.util.ArrayList<>();",
      "      for (int code : Expected.getExpectedTokenCodes(e))",
      "        names.add(Expected.TOKEN[code]);",
      "      System.out.println(\"codes: \" + names);",
      "      System.out.println(\"names: \" + java.util.Arrays.asList(Expected.getExpectedTokenSet(e)));",
      "    }",
      "  }",
      "}");
  }

  @Test
  public void testExpectedTokenCodes()
  {
    Pass.expectPass(() ->
    {
      Runner runner = new Runner();
      assertEquals(0, runner.run(REX, "-java -ll 1 -tree Expected.ebnf", grammar(), driver()), runner.summary());
      runner.compile("Check.java");
      assertEquals(0, runner.run(JAVA, "Check aa"), runner.summary());
      assertEquals("codes: ['b', 'c']\nnames: ['b', 'c']", runner.getStdout().trim().replace("\r", ""), runner.summary());
      Pass.passNormally(runner);
    });
  }
}
