// This file was generated on Wed Dec 2, 2026 22:57 (UTC+01) by REx v7.1-SNAPSHOT which is Copyright (c) 1979-2026 by Gunther Rademacher <grd@gmx.net>
// REx command line: PrintCLike.cpp.template
                                                            #line 1 "PrintCLike.cpp.template"
                                                            /*
                                                             * PrintCLike.hpp
                                                             *
                                                             *  Created on: 31.07.2008
                                                             *      Author: Gunther
                                                             */

                                                            #include "../common/Memory.hpp"

                                                            #include "PrintCLike.hpp"
                                                            #include "OrderedTokenSequenceVector.hpp"
                                                            #include "ItemSet.hpp"

                                                            #include "../common/PtrLess.hpp"
                                                            #include "../common/Format.hpp"
                                                            #include "../common/Encoder.hpp"

                                                            #ifdef TRACE
                                                            int Tracer::level = 0;
                                                            #endif

                                                            void PrintCLike::printCodeSequenceAnnotation(const TokenSequenceSet &t)
                                                            {
                                                              Trace("PrintCLike::printCodeSequenceAnnotation");

                                                              const size_t align = 36;
                                                              print(lineBuffer.c_str());
                                                              size_t lsize = column();
                                                              size_t filler = lsize <= align ? align - lsize : lsize % 2;
                                                              int spaces = lsize + filler;
                                                              size_t width = spaces > 120 ? 0 : 120 - spaces;
                                                              if (width < (120 - align) / 2) width = (120 - align) / 2;
                                                              WString commentContinuation(L"\n");
                                                              commentContinuation += inlineCommentIntroducer();
                                                              WString annotation(t.toString(grammar, commentContinuation.c_str(), L" |", width - 3, 0, false, toBeEscaped));
                                                              wchar_t *indentedAnnotation = Format::reIndent(annotation.c_str(), Math::max(0, static_cast<int>(spaces) - getIndent()));
                                                              print(filler, L" ");
                                                              print(inlineCommentIntroducer());
                                                              print(indentedAnnotation);
                                                              free(indentedAnnotation);
                                                            }

                                                            void PrintCLike::printLookahead(size_t k,
                                                                                            const TokenSequenceSet &prefix,
                                                                                            size_t level,
                                                                                            const CompressedTokenSet *lookahead,
                                                                                            bool findsLookahead)
                                                            {
                                                              Trace("PrintCLike::printLookahead");

                                                              if (lookahead != 0 && ! lookahead->empty())
                                                              {
                                                                if (level > 1 || ! findsLookahead)
                                                                {
                                                            #line 59 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 56 "PrintCLike.cpp.template"
                                                                  const wchar_t *lookaheadType;
                                                                  if (anyWhitespace && lookahead->hasImplicitWhitespace())
                                                                  {
                                                                    lookaheadType = L"W";
                                                                  }
                                                                  else
                                                                  {
                                                                    lookaheadType = L"";
                                                                  }

                                                                  lineBuffer.clear();
                                                                  lineBuffer += thiz();
                                                                  lineBuffer += L"lookahead";
                                                                  lineBuffer += format.toString<wchar_t>(level);
                                                                  lineBuffer += lookaheadType;
                                                                  lineBuffer += L"(";
                                                                  lineBuffer += level == 1 || ! unlimitedLookahead ? L"" : format.toString<wchar_t>(lookahead->prefixCode(grammar->tokenSequenceFactory->tokenBits()));
                                                                  lineBuffer += level == 1 || ! unlimitedLookahead ? L"" : L", ";
                                                                  lineBuffer += grammar->singleLexer ? L"0" : format.toString<wchar_t>(lookahead->getSetNo(grammar->lookaheadSets));
                                                                  lineBuffer += L")";
                                                                  lineBuffer += semicolon();
                                                                  lineBuffer += L" ";

                                                                  printCodeSequenceAnnotation(lookahead->getInitials());
                                                                }

                                                                if (lookahead->getDpi() >= 0)
                                                                {
                                                            #line 90 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 85 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 94 "PrintCLike.cpp"
  append(L"lk = ");
                                                            #line 86 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 98 "PrintCLike.cpp"
  append(L"predict(");
                                                            #line 87 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(lookahead->getDpi()));
                                                            #line 102 "PrintCLike.cpp"
  append(L")");
                                                            #line 88 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                else if (level < k)
                                                                {
                                                                  // this block will be obsolete when "tables" proves to be successful

                                                                  const CompressedTokenSet::CompressedTokenSetByTokenSet &chol(lookahead->getCombinedHigherOrderLookahead());
                                                                  if (! chol.empty())
                                                                  {
                                                                    const wchar_t *switchVar = (level == 1 && lookahead->getDpi() < 0) ? token() : tokenSequence();
                                                                    if (isScala())
                                                                    {
                                                            #line 117 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 101 "PrintCLike.cpp.template"
                                                                      print(switchVar);
                                                            #line 121 "PrintCLike.cpp"
  append(L" match");
                                                            #line 102 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (! isPython())
                                                                    {
                                                            #line 127 "PrintCLike.cpp"
  append(L"\n");
  append(L"switch ");
                                                            #line 106 "PrintCLike.cpp.template"
                                                                      print(ifLeftParen());
                                                                      print(thiz());
                                                                      print(switchVar);
                                                                      print(ifRightParen());
                                                                    }
                                                                    print(leftBrace());
                                                                    ++level;
                                                                    OrderedTokenSequenceVector orderedPrefix(prefix, __FILE__, __LINE__);
                                                                    if (unlimitedLookahead)
                                                                    {
                                                                      const CompressedTokenSet::HigherOrderLookahead &hol(lookahead->getHigherOrderLookahead());
                                                                      for (CompressedTokenSet::HigherOrderLookahead::const_iterator i(hol.begin());
                                                                           i != hol.end();
                                                                           ++i)
                                                                      {
                                                                        Token::Code token = i->first;

                                                                        for (OrderedTokenSequenceVector::const_iterator p = orderedPrefix.begin(); p != orderedPrefix.end(); ++p)
                                                                        {
                                                                          TokenSequence nextPrefix(grammar->tokenSequenceFactory->tokenSequence(*p, grammar->tokenSequence(token)));
                                                            #line 151 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 127 "PrintCLike.cpp.template"
                                                                          lineBuffer.clear();
                                                                          if (isPython())
                                                                          {
                                                                            lineBuffer += L"if ";
                                                                            lineBuffer += L"self.";
                                                                            lineBuffer += switchVar;
                                                                            lineBuffer += L" == ";
                                                                          }
                                                                          else
                                                                          {
                                                                            lineBuffer += L"case ";
                                                                          }
                                                                          lineBuffer += format.toString<wchar_t>(lookahead->localSequenceCode(grammar->tokenSequenceFactory, grammar->tokenSequence(token), grammar->externalTokenCode));
                                                                          lineBuffer += isScala() ? L" => " : L": ";

                                                                          printCodeSequenceAnnotation(nextPrefix);
                                                                          increaseIndent();
                                                                          TokenSequenceSet singleNextPrefixSet;
                                                                          singleNextPrefixSet.insert(nextPrefix);
                                                                          printLookahead(k, singleNextPrefixSet, level, i->second, findsLookahead);
                                                                          if (! isScala() && ! isHaxe() && ! isGo() && ! isPython())
                                                                          {
                                                            #line 176 "PrintCLike.cpp"
  append(L"\n");
  append(L"break");
                                                            #line 150 "PrintCLike.cpp.template"
                                                                            print(semicolon());
                                                                          }
                                                                          decreaseIndent();
                                                                        }
                                                                      }
                                                                    }
                                                                    else
                                                                    {
                                                                      const CompressedTokenSet::CompressedTokenSetByTokenSet &chol = lookahead->getCombinedHigherOrderLookahead();
                                                                      for (CompressedTokenSet::CompressedTokenSetByTokenSet::const_iterator i = chol.begin();
                                                                           i != chol.end();
                                                                           ++i)
                                                                      {
                                                                        const CompressedTokenSet *cts = i->second;
                                                                        const OrderedTokenSequenceVector &ots(i->first);
                                                                        TokenSequenceSet nextPrefixSet;
                                                                        bool firstJ = true;
                                                                        size_t cases = orderedPrefix.size() * ots.size();
                                                                        for (OrderedTokenSequenceVector::const_iterator p = orderedPrefix.begin(); p != orderedPrefix.end(); )
                                                                        {
                                                                          const TokenSequence &otsv(*p);
                                                                          ++p;
                                                                          bool lastP = p == orderedPrefix.end();
                                                                          for (OrderedTokenSequenceVector::const_iterator j = ots.begin(); j != ots.end(); )
                                                                          {
                                                                            TokenSequence nextPrefix(grammar->tokenSequenceFactory->tokenSequence(otsv, *j));
                                                                            ++j;
                                                                            bool lastJ = lastP && j == ots.end();
                                                                            nextPrefixSet.insert(nextPrefix);
                                                            #line 209 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 180 "PrintCLike.cpp.template"
                                                                            lineBuffer.clear();
                                                                            if (isPython())
                                                                            {
                                                                              if (i == chol.begin())
                                                                              {
                                                                                lineBuffer += firstJ ? L"if " : L"   ";
                                                                              }
                                                                              else
                                                                              {
                                                                                lineBuffer += firstJ ? L"elif " : L"     ";
                                                                              }
                                                                              if (cases > 1)
                                                                                lineBuffer += firstJ ? L"(" : L" ";
                                                                              lineBuffer += L"self.";
                                                                              lineBuffer += switchVar;
                                                                              lineBuffer += L" == ";
                                                                              lineBuffer += format.toString<wchar_t>(CompressedTokenSet::uniqueSequenceCode(grammar->tokenSequenceFactory, nextPrefix, grammar->externalTokenCode));
                                                                              if (lastJ)
                                                                              {
                                                                                if (cases > 1)
                                                                                  lineBuffer += L")";
                                                                                lineBuffer += L":";
                                                                              }
                                                                              else
                                                                              {
                                                                                lineBuffer += L" or";
                                                                              }
                                                                            }
                                                                            else
                                                                            {
                                                                              lineBuffer += (! isScala() && ! isHaxe() && ! isGo()) || firstJ ? L"case "
                                                                                                                                     : isGo() ? L"     "
                                                                                                                                              : L"   | ";
                                                                              lineBuffer += format.toString<wchar_t>(CompressedTokenSet::uniqueSequenceCode(grammar->tokenSequenceFactory, nextPrefix, grammar->externalTokenCode));
                                                                              lineBuffer += ! isScala() && ! isHaxe() && ! isGo() && ! isPython() ? L": "
                                                                                                                                        : ! lastJ ? (isGo() ? L", " : L" ")
                                                                                                                                     : (isScala() ? L" => " : L": ");
                                                                            }
                                                                            printCodeSequenceAnnotation(nextPrefix);
                                                                            firstJ = false;
                                                                          }
                                                                        }
                                                                        increaseIndent();
                                                                        printLookahead(k, nextPrefixSet, level, cts, findsLookahead);
                                                                        if (! isScala() && ! isHaxe() && ! isGo() && ! isPython())
                                                                        {
                                                            #line 258 "PrintCLike.cpp"
  append(L"\n");
  append(L"break");
                                                            #line 227 "PrintCLike.cpp.template"
                                                                          print(semicolon());
                                                                        }
                                                                        decreaseIndent();
                                                                      }
                                                                    }

                                                                    --level;
                                                                    if (isScala())
                                                                    {
                                                            #line 271 "PrintCLike.cpp"
  append(L"\n");
  append(L"case _ =>");
                                                            #line 237 "PrintCLike.cpp.template"
                                                                    }

                                                                    if (level == 1)
                                                                    {
                                                                      if (isPython())
                                                                      {
                                                            #line 281 "PrintCLike.cpp"
  append(L"\n");
  append(L"else:");
                                                            #line 244 "PrintCLike.cpp.template"
                                                                      }
                                                                      else if (! isScala())
                                                                      {
                                                            #line 288 "PrintCLike.cpp"
  append(L"\n");
  append(L"default:");
                                                            #line 248 "PrintCLike.cpp.template"
                                                                      }
                                                                      increaseIndent();
                                                            #line 294 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 251 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 298 "PrintCLike.cpp"
  append(L"lk = ");
                                                            #line 252 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 302 "PrintCLike.cpp"
  append(L"l1");
                                                            #line 253 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                                      if (isCpp() || isCSharp())
                                                                      {
                                                            #line 308 "PrintCLike.cpp"
  append(L"\n");
  append(L"break");
                                                            #line 257 "PrintCLike.cpp.template"
                                                                        print(semicolon());
                                                                      }
                                                                      decreaseIndent();
                                                                    }
                                                                    print(rightBrace());
                                                                  }
                                                                }
                                                              }
                                                            }

                                                            void PrintCLike::printMatch(const CompressedTokenSet *lookahead,
                                                                                        size_t k,
                                                                                        int backtrackedCaseId,
                                                                                        const TokenSequenceSet &ts,
                                                                                        MatchType matchType,
                                                                                        bool invert,
                                                                                        int caseId,
                                                                                        const wchar_t *prefix)
                                                            {
                                                              Trace("PrintCLike::printMatch");

                                                              const wchar_t *logicalAnd = isPython() ? L" and " : L" && ";
                                                              const wchar_t *logicalOr  = isPython() ? L" or " : L" || ";

                                                              matchType = (! invert) ? matchType : matchType == IF ? IFNOT : IF;
                                                              const wchar_t *comparison = matchType == IFNOT ? L" != "    : L" == "  ;
                                                              const wchar_t *connector  = matchType == IFNOT ? logicalAnd : logicalOr;

                                                              bool multipleMatchCodes = (backtrackedCaseId && ! ts.empty())
                                                                                     || ((lookahead == 0 || lookahead->getDpi() < 0) && ts.size() > 1);
                                                              const wchar_t *healthCheckConnector  = invert ? logicalOr : logicalAnd;
                                                              bool needParenthesis = multipleMatchCodes
                                                                                  && healthCheckConnector != connector
                                                                                  && (isCpp() || connector == logicalOr);
                                                              bool trying = false;

                                                              if (*prefix)
                                                              {
                                                                trying = hasBacktracking
                                                                      && grammar->noThrow
                                                                      && methodPrefix == methodPrefixTry;
                                                                lineBuffer = prefix;
                                                                lineBuffer += L" ";
                                                                lineBuffer += isPython() && multipleMatchCodes ? L"(" : ifLeftParen();
                                                                if (trying)
                                                                {
                                                                  if (invert) lineBuffer += isPython() ? L"not " : L"! ";
                                                                  lineBuffer += thiz();
                                                                  lineBuffer += L"viable";
                                                                  lineBuffer += healthCheckConnector;
                                                                  if (needParenthesis)
                                                                  {
                                                                    lineBuffer += L"(";
                                                                  }
                                                                }
                                                              }
                                                              size_t prefixSize = lineBuffer.size();

                                                              const TokenSequence *previousCodeSequence = 0;
                                                              const TokenSequence *codeSequence = 0;

                                                              const wchar_t *matchVariable = k == 0
                                                                                           ? L"code"
                                                                                           : k == 1 && backtrackedCaseId == 0 && (lookahead == 0 || lookahead->getDpi() < 0)
                                                                                           ? token()
                                                                                           : tokenSequence();
                                                              bool first = true;

                                                              OrderedTokenSequenceVector v(ts, __FILE__, __LINE__);
                                                              for (OrderedTokenSequenceVector::const_iterator i = v.begin(); ; )
                                                              {
                                                                const wchar_t *matchCode;
                                                                bool forBacktrack = false;
                                                                if (backtrackedCaseId)
                                                                {
                                                                  matchCode = format.toString<wchar_t>(- backtrackedCaseId);
                                                                  forBacktrack = true;
                                                                  backtrackedCaseId = 0;
                                                                }
                                                                else if (lookahead && lookahead->getDpi() >= 0 && i != v.end())
                                                                {
                                                                  matchCode = format.toString<wchar_t>(caseId);
                                                                  i = v.end();
                                                                }
                                                                else if (! (i != v.end()))
                                                                {
                                                                  break;
                                                                }
                                                                else
                                                                {
                                                                  codeSequence = &*i;
                                                                  ++i;
                                                                  matchCode = ! unlimitedLookahead
                                                                            ? format.toString<wchar_t>(CompressedTokenSet::uniqueSequenceCode(grammar->tokenSequenceFactory, *codeSequence, grammar->externalTokenCode))
                                                                            : lookahead
                                                                            ? format.toString<wchar_t>(lookahead->localSequenceCode(grammar->tokenSequenceFactory, *codeSequence, grammar->externalTokenCode))
                                                                            : format.toString<wchar_t>(grammar->externalTokenCode[codeSequence->first()]);
                                                                }

                                                                switch (matchType)
                                                                {
                                                                case IF:
                                                                case IFNOT:
                                                                  if (! first)
                                                                  {
                                                                    if (isGo() || isPython())
                                                                    {
                                                                      lineBuffer.append(connector, wcslen(connector) - 1);
                                                                    }
                                                                    if (previousCodeSequence)
                                                                    {
                                                                      lineBuffer += L" ";
                                                                      printCodeSequenceAnnotation(*previousCodeSequence);
                                                                    }
                                                                    else
                                                                    {
                                                                      print(lineBuffer.c_str());
                                                                    }

                                                                    if (isGo() || isPython())
                                                                    {
                                                                      lineBuffer.assign(prefixSize, L' ');
                                                                    }
                                                                    else
                                                                    {
                                                                      if (prefixSize < 4)
                                                                      {
                                                                        internalerr();
                                                                      }
                                                                      lineBuffer.assign(prefixSize - 4, L' ');
                                                                      lineBuffer += connector;
                                                                    }
                                                                  }
                                                            #line 445 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 391 "PrintCLike.cpp.template"
                                                                  if (k) lineBuffer += thiz();
                                                                  lineBuffer += matchVariable;
                                                                  lineBuffer += comparison;
                                                                  lineBuffer += matchCode;
                                                                  break;

                                                                case CASE:
                                                            #line 455 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 399 "PrintCLike.cpp.template"
                                                                  lineBuffer.clear();
                                                                  if (isScala())
                                                                  {
                                                                    lineBuffer += first ? L"case " : L"   | ";
                                                                    lineBuffer += matchCode;
                                                                    lineBuffer += i == v.end() ? L" =>" : L"";
                                                                  }
                                                                  else if (isHaxe())
                                                                  {
                                                                    lineBuffer += first ? L"case " : L"   | ";
                                                                    lineBuffer += forBacktrack && i != v.end() ? L"(" : L"";
                                                                    lineBuffer += matchCode;
                                                                    lineBuffer += forBacktrack && i != v.end() ? L")" : L"";
                                                                    lineBuffer += i == v.end() ? L":" : L"";
                                                                  }
                                                                  else if (isGo())
                                                                  {
                                                                    lineBuffer += first ? L"case " : L"     ";
                                                                    lineBuffer += matchCode;
                                                                    lineBuffer += i == v.end() ? L":" : L",";
                                                                  }
                                                                  else if (isPython())
                                                                  {
                                                                    if (first)
                                                                    {
                                                                      lineBuffer += caseId == 1 ? L"if " : L"elif ";
                                                                      if (multipleMatchCodes)
                                                                      {
                                                                        lineBuffer += L"(";
                                                                      }
                                                                    }
                                                                    else
                                                                    {
                                                                      lineBuffer += caseId == 1 ? L"   " : L"     ";
                                                                      if (multipleMatchCodes)
                                                                      {
                                                                        lineBuffer += L" ";
                                                                      }
                                                                    }
                                                                    lineBuffer += L"self.";
                                                                    lineBuffer += matchVariable;
                                                                    lineBuffer += L" == ";
                                                                    lineBuffer += matchCode;
                                                                    if (i == v.end())
                                                                    {
                                                                      if (multipleMatchCodes)
                                                                      {
                                                                        lineBuffer += L"):";
                                                                      }
                                                                      else
                                                                      {
                                                                        lineBuffer += L":";
                                                                      }
                                                                    }
                                                                    else
                                                                    {
                                                                      lineBuffer += L" or ";
                                                                    }
                                                                  }
                                                                  else // not Scala, not Haxe, not Go, not Python
                                                                  {
                                                                    lineBuffer += L"case ";
                                                                    lineBuffer += matchCode;
                                                                    lineBuffer += L":";
                                                                  }
                                                                  if (codeSequence)
                                                                  {
                                                                    lineBuffer += L" ";
                                                                    printCodeSequenceAnnotation(*codeSequence);
                                                                  }
                                                                  else
                                                                  {
                                                                    print(lineBuffer.c_str());
                                                                  }
                                                                  break;

                                                                default:
                                                                  internalerr();
                                                                  break;
                                                                }
                                                                previousCodeSequence = codeSequence;
                                                                first = false;
                                                              }

                                                              if (! first && *prefix)
                                                              {
                                                                if (trying && needParenthesis)
                                                                {
                                                                  lineBuffer += L")";
                                                                }
                                                                if (isPython() && multipleMatchCodes)
                                                                {
                                                                  lineBuffer += L")";
                                                                }
                                                                lineBuffer += ifRightParen();
                                                                lineBuffer += wcsstr(leftBrace(), L"\n") ? L"" : leftBrace();

                                                                if (previousCodeSequence)
                                                                {
                                                                  lineBuffer += L" ";
                                                                  printCodeSequenceAnnotation(*previousCodeSequence);
                                                                }
                                                                else
                                                                {
                                                                  print(lineBuffer.c_str());
                                                                }
                                                                print(wcsstr(leftBrace(), L"\n") ? leftBrace() : L"");
                                                              }
                                                            }

                                                            void PrintCLike::printConsume(Token::Code code)
                                                            {
                                                              Trace("PrintCLike::printConsume");
                                                            #line 571 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 513 "PrintCLike.cpp.template"
                                                              lineBuffer.clear();
                                                              lineBuffer += thiz();
                                                              lineBuffer += L"consume";
                                                              if ((tree || hasBacktracking) && methodPrefix == methodPrefixTry)
                                                              {
                                                                lineBuffer += L"T";
                                                                consumeMethods = 2;
                                                              }
                                                              lineBuffer += L"(";
                                                              lineBuffer += format.toString<wchar_t>(grammar->externalTokenCode[code]);
                                                              lineBuffer += L")";
                                                              lineBuffer += semicolon();
                                                              lineBuffer += L" ";
                                                              printCodeSequenceAnnotation(grammar->tokenSequence(code));
                                                            }

                                                            void PrintCLike::visitNodeList(Node *firstNode)
                                                            {
                                                              Trace("PrintCLike::visitNodeList");

                                                              if (firstNode)
                                                              {
                                                                bool doIndent = firstNode->getParent()
                                                                             && firstNode->getParent() != grammar
                                                                             && ! firstNode->getParent()->isSequence();
                                                                if (doIndent)
                                                                {
                                                                  increaseIndent();
                                                                }
                                                                for (Node *node = firstNode; node; node = node->followingSibling)
                                                                {
                                                                  node->accept(*this);
                                                                }
                                                                if (doIndent) decreaseIndent();
                                                              }
                                                            }

                                                            void PrintCLike::visitOptional(Optional *node)
                                                            {
                                                              Trace("PrintCLike::visitOptional");

                                                              printLookahead(node->k, *grammar->epsilon, 1, node->getLookahead(), node->findsLookahead);
                                                              printASICall(node);
                                                              printBacktracking(node,
                                                                                node->getLookahead(),
                                                                                node->conflictCaseId,
                                                                                node->conflictId,
                                                                                node->firstElementChild);

                                                              MatchType matchType;
                                                              const TokenSequenceSet &match = node->firstElementChild->getMatch(matchType);
                                                              printMatch(node->getLookahead(),
                                                                         node->k,
                                                                         node->conflicts(node->k) == 0 ? 0 : matchType == IF ? 1 : 2,
                                                                         match,
                                                                         matchType,
                                                                         false,
                                                                         1,
                                                                         L"if");
                                                              Visitor::visitNodeWithChildren(node);
                                                              print(rightBrace());
                                                            }

                                                            void PrintCLike::visitZeroOrMore(ZeroOrMore *node)
                                                            {
                                                              Trace("PrintCLike::visitZeroOrMore");

                                                              if (isScala() || isHaxe())
                                                              {
                                                                if (node->loopId == 0)
                                                                  node->loopId = ++loopId;
                                                            #line 645 "PrintCLike.cpp"
  append(L"\n");
  append(L"var c");
                                                            #line 585 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(node->loopId));
                                                            #line 650 "PrintCLike.cpp"
  append(L" = true");
                                                            #line 586 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 654 "PrintCLike.cpp"
  append(L"\n");
  append(L"while (c");
                                                            #line 588 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(node->loopId));
                                                                if (hasBacktracking && grammar->noThrow)
                                                                {
                                                            #line 661 "PrintCLike.cpp"
  append(L" && ");
                                                            #line 591 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 665 "PrintCLike.cpp"
  append(L"viable");
                                                            #line 592 "PrintCLike.cpp.template"
                                                                }
                                                            #line 669 "PrintCLike.cpp"
  append(L")");
                                                            #line 593 "PrintCLike.cpp.template"
                                                              }
                                                              else if (isGo())
                                                              {
                                                            #line 675 "PrintCLike.cpp"
  append(L"\n");
  append(L"for");
                                                            #line 597 "PrintCLike.cpp.template"
                                                                if (hasBacktracking && grammar->noThrow)
                                                                {
                                                            #line 681 "PrintCLike.cpp"
  append(L" this.viable");
                                                            #line 599 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              else if (isPython())
                                                              {
                                                            #line 688 "PrintCLike.cpp"
  append(L"\n");
  append(L"while ");
                                                            #line 604 "PrintCLike.cpp.template"
                                                                if (hasBacktracking && grammar->noThrow)
                                                                {
                                                            #line 694 "PrintCLike.cpp"
  append(L"self.viable");
                                                            #line 606 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 700 "PrintCLike.cpp"
  append(L"True");
                                                            #line 609 "PrintCLike.cpp.template"
                                                                }
                                                            #line 704 "PrintCLike.cpp"
  append(L":");
                                                            #line 610 "PrintCLike.cpp.template"
                                                              }
                                                              else if (hasBacktracking && grammar->noThrow)
                                                              {
                                                            #line 710 "PrintCLike.cpp"
  append(L"\n");
  append(L"while (");
                                                            #line 614 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 715 "PrintCLike.cpp"
  append(L"viable)");
                                                            #line 615 "PrintCLike.cpp.template"
                                                              }
                                                              else
                                                              {
                                                            #line 721 "PrintCLike.cpp"
  append(L"\n");
  append(L"for (;;)");
                                                            #line 619 "PrintCLike.cpp.template"
                                                              }
                                                              print(leftBrace());
                                                              increaseIndent();

                                                              printLookahead(node->k, *grammar->epsilon, 1, node->getLookahead(), node->findsLookahead);
                                                              printASICall(node);
                                                              printBacktracking(node,
                                                                                node->getLookahead(),
                                                                                node->conflictCaseId,
                                                                                node->conflictId,
                                                                                node->firstElementChild);

                                                              MatchType matchType;
                                                              const TokenSequenceSet &match = node->firstElementChild->getMatch(matchType);
                                                              int backtrackedCaseId = node->conflicts(node->k) == 0 ? 0 : matchType == IF ? 1 : 2;
                                                              const wchar_t *prefix = L"if";
                                                              if (backtrackedCaseId && isScala())
                                                              {
                                                            #line 743 "PrintCLike.cpp"
  append(L"\n");
  append(L"if (lk == -3) {\n");
  append(L"}");
                                                            #line 639 "PrintCLike.cpp.template"
                                                                prefix = L"else if";
                                                              }
                                                              printMatch(node->getLookahead(),
                                                                         node->k,
                                                                         backtrackedCaseId,
                                                                         match,
                                                                         matchType,
                                                                         true,
                                                                         1,
                                                                         prefix);
                                                              if (isScala())
                                                              {
                                                            #line 760 "PrintCLike.cpp"
  append(L"\n");
  append(L"  c");
                                                            #line 652 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(node->loopId));
                                                            #line 765 "PrintCLike.cpp"
  append(L" = false\n");
  append(L"}\n");
  append(L"else {");
                                                            #line 655 "PrintCLike.cpp.template"
                                                                increaseIndent();
                                                              }
                                                              else
                                                              {
                                                            #line 774 "PrintCLike.cpp"
  append(L"\n");
  append(L"  break");
                                                            #line 660 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                print(rightBrace());
                                                              }
                                                              decreaseIndent();
                                                              Visitor::visitNodeWithChildren(node);
                                                              if (isScala())
                                                              {
                                                            #line 785 "PrintCLike.cpp"
  append(L"\n");
  append(L"}");
                                                            #line 668 "PrintCLike.cpp.template"
                                                                decreaseIndent();
                                                              }
                                                              print(rightBrace());
                                                            }

                                                            void PrintCLike::visitOneOrMore(OneOrMore *node)
                                                            {
                                                              Trace("PrintCLike::visitOneOrMore");

                                                              bool nestedTry = methodPrefix == methodPrefixTry
                                                                            && node->conflicts(node->k);
                                                              if (nestedTry)
                                                              {
                                                                decreaseIndent();
                                                                Visitor::visitNodeWithChildren(node);
                                                                increaseIndent();
                                                              }
                                                              if (isScala() || isHaxe())
                                                              {
                                                                if (node->loopId == 0)
                                                                  node->loopId = ++loopId;
                                                            #line 810 "PrintCLike.cpp"
  append(L"\n");
  append(L"var c");
                                                            #line 690 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(node->loopId));
                                                            #line 815 "PrintCLike.cpp"
  append(L" = true");
                                                            #line 691 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 819 "PrintCLike.cpp"
  append(L"\n");
  append(L"while (c");
                                                            #line 693 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(node->loopId));
                                                                if (hasBacktracking && grammar->noThrow)
                                                                {
                                                            #line 826 "PrintCLike.cpp"
  append(L" && ");
                                                            #line 696 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 830 "PrintCLike.cpp"
  append(L"viable");
                                                            #line 697 "PrintCLike.cpp.template"
                                                                }
                                                            #line 834 "PrintCLike.cpp"
  append(L")");
                                                            #line 698 "PrintCLike.cpp.template"
                                                              }
                                                              else if (isGo())
                                                              {
                                                            #line 840 "PrintCLike.cpp"
  append(L"\n");
  append(L"for");
                                                            #line 702 "PrintCLike.cpp.template"
                                                                if (hasBacktracking && grammar->noThrow)
                                                                {
                                                            #line 846 "PrintCLike.cpp"
  append(L" this.viable");
                                                            #line 704 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              else if (hasBacktracking && grammar->noThrow)
                                                              {
                                                            #line 853 "PrintCLike.cpp"
  append(L"\n");
  append(L"while ");
                                                            #line 709 "PrintCLike.cpp.template"
                                                                print(ifLeftParen());
                                                                print(thiz());
                                                            #line 859 "PrintCLike.cpp"
  append(L"viable");
                                                            #line 711 "PrintCLike.cpp.template"
                                                                print(ifRightParen());
                                                              }
                                                              else if (isPython())
                                                              {
                                                            #line 866 "PrintCLike.cpp"
  append(L"\n");
  append(L"while True:");
                                                            #line 716 "PrintCLike.cpp.template"
                                                              }
                                                              else
                                                              {
                                                            #line 873 "PrintCLike.cpp"
  append(L"\n");
  append(L"for (;;)");
                                                            #line 720 "PrintCLike.cpp.template"
                                                              }
                                                              print(leftBrace());
                                                              if (! nestedTry)
                                                              {
                                                                Visitor::visitNodeWithChildren(node);
                                                              }

                                                              increaseIndent();
                                                              printLookahead(node->k, *grammar->epsilon, 1, node->getLookahead(), node->findsLookahead);
                                                              printASICall(node);
                                                              printBacktracking(node,
                                                                                node->getLookahead(),
                                                                                node->conflictCaseId,
                                                                                node->conflictId,
                                                                                node->firstElementChild);

                                                              MatchType matchType;
                                                              const TokenSequenceSet &match = node->firstElementChild->getMatch(matchType);
                                                              int backtrackedCaseId = node->conflicts(node->k) == 0 ? 0 : matchType == IF ? 1 : 2;
                                                              const wchar_t *prefix = L"if";
                                                              if (backtrackedCaseId && isScala())
                                                              {
                                                            #line 899 "PrintCLike.cpp"
  append(L"\n");
  append(L"if (lk == -3) {\n");
  append(L"}");
                                                            #line 744 "PrintCLike.cpp.template"
                                                                prefix = L"else if";
                                                              }
                                                              printMatch(node->getLookahead(),
                                                                         node->k,
                                                                         backtrackedCaseId,
                                                                         match,
                                                                         matchType,
                                                                         true,
                                                                         1,
                                                                         prefix);
                                                              if (! isScala())
                                                              {
                                                            #line 916 "PrintCLike.cpp"
  append(L"\n");
  append(L"  break");
                                                            #line 757 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                              }
                                                              else
                                                              {
                                                            #line 924 "PrintCLike.cpp"
  append(L"\n");
  append(L"  c");
                                                            #line 762 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(node->loopId));
                                                            #line 929 "PrintCLike.cpp"
  append(L" = false");
                                                            #line 763 "PrintCLike.cpp.template"
                                                              }
                                                              print(rightBrace());
                                                              if (nestedTry)
                                                              {
                                                                if (isScala())
                                                                {
                                                            #line 938 "PrintCLike.cpp"
  append(L"\n");
  append(L"else {");
                                                            #line 770 "PrintCLike.cpp.template"
                                                                }
                                                                decreaseIndent();
                                                                Visitor::visitNodeWithChildren(node);
                                                                increaseIndent();

                                                                if (isScala())
                                                                {
                                                            #line 949 "PrintCLike.cpp"
  append(L"\n");
  append(L"}");
                                                            #line 778 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              decreaseIndent();
                                                              print(rightBrace());
                                                            }

                                                            void PrintCLike::printCase(const CompressedTokenSet *lookahead, size_t k, Node *c, int backtrackedCaseId)
                                                            {
                                                              Trace("PrintCLike::printCase");

                                                              Node *e = c->element();
                                                              MatchType matchType;
                                                              const TokenSequenceSet &match = e->getMatch(matchType);

                                                              size_t s = 0;

                                                              if (matchType == DEFAULT)
                                                              {
                                                                if (isScala())
                                                                {
                                                            #line 973 "PrintCLike.cpp"
  append(L"\n");
  append(L"case _ =>");
                                                            #line 799 "PrintCLike.cpp.template"
                                                                }
                                                                else if (! isPython())
                                                                {
                                                            #line 980 "PrintCLike.cpp"
  append(L"\n");
  append(L"default:");
                                                            #line 803 "PrintCLike.cpp.template"
                                                                }
                                                                s = size();
                                                                if (   hasBacktracking
                                                                    && grammar->noThrow
                                                                    && c->getParent()->conflicts(k))
                                                                {
                                                                  increaseIndent();
                                                            #line 991 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 811 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                                  print(thiz());
                                                            #line 997 "PrintCLike.cpp"
  append(L"viable");
                                                            #line 813 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  print(leftBrace());
                                                                }
                                                              }
                                                              else
                                                              {
                                                                if (match.empty() && backtrackedCaseId == 0)
                                                                  return;
                                                                printMatch(lookahead,
                                                                           k,
                                                                           backtrackedCaseId,
                                                                           match,
                                                                           matchType,
                                                                           false,
                                                                           e->caseId,
                                                                           L"");
                                                              }
                                                              increaseIndent();
                                                              if (c->hasActiveProcessingInstruction())
                                                              {
                                                                if (*leftBrace() != 0 && *leftBrace() != L'\n')
                                                                {
                                                                  print(L"\n");
                                                                  print(leftBrace() + (*leftBrace() == L' ' ? 1 : 0));
                                                                }
                                                                else
                                                                {
                                                                  print(leftBrace());
                                                                }
                                                                if (! isPython())
                                                                  increaseIndent();

                                                                c->accept(*this);

                                                                if (! isPython())
                                                                  decreaseIndent();
                                                                print(rightBrace());
                                                              }
                                                              else
                                                              {
                                                                size_t s = size();
                                                                c->accept(*this);
                                                                if (isPython() && s == size())
                                                                {
                                                            #line 1044 "PrintCLike.cpp"
  append(L"\n");
  append(L"pass");
                                                            #line 858 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              decreaseIndent();
                                                              if (matchType == DEFAULT
                                                               && hasBacktracking
                                                               && grammar->noThrow
                                                               && c->getParent()->conflicts(k))
                                                              {
                                                                decreaseIndent(2);
                                                                print(rightBrace());
                                                                increaseIndent();
                                                              }
                                                              if (   ((matchType != DEFAULT || s == size()) && ! isScala() && ! isHaxe() && ! isGo() && ! isPython())
                                                                  || isCpp()
                                                                  || isCSharp())
                                                              {
                                                            #line 1064 "PrintCLike.cpp"
  append(L"\n");
  append(L"  break");
                                                            #line 875 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                              }
                                                              if (isPython() && s == size())
                                                              {
                                                                unprint(column() + 1);
                                                              }
                                                            }

                                                            int PrintCLike::nestedConflictLevel(Node *node)
                                                            {
                                                              Trace("PrintCLike::nestedConflictLevel");

                                                              int level = 0;
                                                              for (node = node->getParent(); node; node = node->getParent())
                                                              {
                                                                if (node->k > 0 && node->conflicts(node->k))
                                                                {
                                                                  ++level;
                                                                }
                                                              }
                                                              return level;
                                                            }

                                                            void PrintCLike::saveContext(int ncl)
                                                            {
                                                              Trace("PrintCLike::saveContext");
                                                            #line 1094 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 902 "PrintCLike.cpp.template"
                                                              print(intVal());
                                                            #line 1098 "PrintCLike.cpp"
  append(L"b0");
                                                            #line 903 "PrintCLike.cpp.template"
                                                              print(L'A' + ncl);
                                                              print(assign());
                                                              print(thiz());
                                                            #line 1104 "PrintCLike.cpp"
  append(L"b0; ");
                                                            #line 906 "PrintCLike.cpp.template"
                                                              print(intVal());
                                                            #line 1108 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 907 "PrintCLike.cpp.template"
                                                              print(L'A' + ncl);
                                                              print(assign());
                                                              print(thiz());
                                                            #line 1114 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 910 "PrintCLike.cpp.template"
                                                              for (size_t k = 1; k <= grammar->k; ++k)
                                                              {
                                                            #line 1119 "PrintCLike.cpp"
  append(L"; ");
                                                            #line 912 "PrintCLike.cpp.template"
                                                                print(intVal());
                                                            #line 1123 "PrintCLike.cpp"
  append(L"l");
                                                            #line 913 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                                print(L'A' + ncl);
                                                                print(assign());
                                                                print(thiz());
                                                            #line 1130 "PrintCLike.cpp"
  append(L"l");
                                                            #line 917 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                                print(semicolon());
                                                            #line 1135 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 920 "PrintCLike.cpp.template"
                                                                print(intVal());
                                                            #line 1139 "PrintCLike.cpp"
  append(L"b");
                                                            #line 921 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                                print(L'A' + ncl);
                                                                print(assign());
                                                                print(thiz());
                                                            #line 1146 "PrintCLike.cpp"
  append(L"b");
                                                            #line 925 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                            #line 1150 "PrintCLike.cpp"
  append(L"; ");
                                                            #line 926 "PrintCLike.cpp.template"
                                                                print(intVal());
                                                            #line 1154 "PrintCLike.cpp"
  append(L"e");
                                                            #line 927 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                                print(L'A' + ncl);
                                                                print(assign());
                                                                print(thiz());
                                                            #line 1161 "PrintCLike.cpp"
  append(L"e");
                                                            #line 931 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                              }
                                                              print(semicolon());
                                                            }

                                                            void PrintCLike::restoreContext(int ncl)
                                                            {
                                                              Trace("PrintCLike::restoreContext");
                                                            #line 1172 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 940 "PrintCLike.cpp.template"
                                                              print(thiz());
                                                            #line 1176 "PrintCLike.cpp"
  append(L"b0 = b0");
                                                            #line 941 "PrintCLike.cpp.template"
                                                              print(L'A' + ncl);
                                                            #line 1180 "PrintCLike.cpp"
  append(L"; ");
                                                            #line 942 "PrintCLike.cpp.template"
                                                              print(thiz());
                                                            #line 1184 "PrintCLike.cpp"
  append(L"e0 = e0");
                                                            #line 943 "PrintCLike.cpp.template"
                                                              print(L'A' + ncl);
                                                            #line 1188 "PrintCLike.cpp"
  append(L";");
                                                            #line 944 "PrintCLike.cpp.template"
                                                              for (size_t k = 1; k <= grammar->k; ++k)
                                                              {
                                                            #line 1193 "PrintCLike.cpp"
  append(L" ");
                                                            #line 946 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 1197 "PrintCLike.cpp"
  append(L"l");
                                                            #line 947 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                            #line 1201 "PrintCLike.cpp"
  append(L" = l");
                                                            #line 948 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                                print(L'A' + ncl);
                                                                if (isPython())
                                                                {
                                                            #line 1208 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 953 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 1214 "PrintCLike.cpp"
  append(L"; ");
                                                            #line 956 "PrintCLike.cpp.template"
                                                                }
                                                            #line 1218 "PrintCLike.cpp"
  append(L"if ");
                                                            #line 957 "PrintCLike.cpp.template"
                                                                print(ifLeftParen());
                                                                print(thiz());
                                                            #line 1223 "PrintCLike.cpp"
  append(L"l");
                                                            #line 959 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                            #line 1227 "PrintCLike.cpp"
  append(L" == 0");
                                                            #line 960 "PrintCLike.cpp.template"
                                                                print(ifRightParen());
                                                                if (isPython())
                                                                {
                                                                  increaseIndent();
                                                            #line 1234 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 965 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 1240 "PrintCLike.cpp"
  append(L" {");
                                                            #line 968 "PrintCLike.cpp.template"
                                                                }
                                                                print(thiz());
                                                            #line 1245 "PrintCLike.cpp"
  append(L"end = e");
                                                            #line 970 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k - 1));
                                                                print(L'A' + ncl);
                                                                print(semicolon());
                                                                if (isPython())
                                                                {
                                                                  decreaseIndent();
                                                            #line 1254 "PrintCLike.cpp"
  append(L"\n");
  append(L"else:");
                                                            #line 977 "PrintCLike.cpp.template"
                                                                  increaseIndent();
                                                                }
                                                                else
                                                                {
                                                            #line 1262 "PrintCLike.cpp"
  append(L"} else {");
                                                            #line 981 "PrintCLike.cpp.template"
                                                                }
                                                            #line 1266 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 983 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 1270 "PrintCLike.cpp"
  append(L"b");
                                                            #line 984 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                            #line 1274 "PrintCLike.cpp"
  append(L" = b");
                                                            #line 985 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                                print(L'A' + ncl);
                                                            #line 1279 "PrintCLike.cpp"
  append(L"; ");
                                                            #line 987 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 1283 "PrintCLike.cpp"
  append(L"e");
                                                            #line 988 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                            #line 1287 "PrintCLike.cpp"
  append(L" = e");
                                                            #line 989 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                                print(L'A' + ncl);
                                                            #line 1292 "PrintCLike.cpp"
  append(L";");
                                                            #line 991 "PrintCLike.cpp.template"
                                                              }
                                                            #line 1296 "PrintCLike.cpp"
  append(L" ");
                                                            #line 992 "PrintCLike.cpp.template"
                                                              print(thiz());
                                                            #line 1300 "PrintCLike.cpp"
  append(L"end = e");
                                                            #line 993 "PrintCLike.cpp.template"
                                                              print(format.toString<wchar_t>(grammar->k));
                                                              print(L'A' + ncl);
                                                              print(semicolon());
                                                            #line 1306 "PrintCLike.cpp"
  append(L" ");
                                                            #line 996 "PrintCLike.cpp.template"
                                                              for (size_t k = 1; k <= grammar->k; ++k)
                                                              {
                                                                if (isPython())
                                                                {
                                                                  decreaseIndent();
                                                                }
                                                                else
                                                                {
                                                            #line 1317 "PrintCLike.cpp"
  append(L"}");
                                                            #line 1004 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              if (grammar->noThrow)
                                                              {
                                                            #line 1324 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1009 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 1328 "PrintCLike.cpp"
  append(L"viable = ");
                                                            #line 1010 "PrintCLike.cpp.template"
                                                                if (isPython())
                                                                {
                                                            #line 1333 "PrintCLike.cpp"
  append(L"T");
                                                            #line 1012 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 1339 "PrintCLike.cpp"
  append(L"t");
                                                            #line 1015 "PrintCLike.cpp.template"
                                                                }
                                                            #line 1343 "PrintCLike.cpp"
  append(L"rue");
                                                            #line 1016 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                              }
                                                            }

                                                            void PrintCLike::printBacktracking(Node *node,
                                                                                               const CompressedTokenSet *lookahead,
                                                                                               int conflictCaseId,
                                                                                               int conflictId,
                                                                                               Node *predicate)
                                                            {
                                                              Trace("PrintCLike::printBacktracking");

                                                              if (node->conflicts(node->k))
                                                              {
                                                                NodeList cases(false);
                                                                cases.push_back(predicate);
                                                                cases.push_back(predicate);
                                                                printBacktracking(node,
                                                                                  lookahead,
                                                                                  conflictCaseId,
                                                                                  conflictId,
                                                                                  cases);

                                                              }
                                                            }

                                                            void PrintCLike::printBacktracking(Node *node,
                                                                                               const CompressedTokenSet *lookahead,
                                                                                               int conflictCaseId,
                                                                                               int conflictId,
                                                                                               const NodeList &cases)
                                                            {
                                                              Trace("PrintCLike::printBacktracking");

                                                              if (node->conflicts(node->k))
                                                              {
                                                                // printf("grammar->k %d node->k %d\n", grammar->k, node->k);

                                                                MatchType conflictMatchType;
                                                                const TokenSequenceSet &conflictMatch = node->getConflictMatch(conflictMatchType);
                                                                if (! conflictMatch.empty())
                                                                {
                                                                  if (lookahead && lookahead->getDpi() >= 0 && conflictMatchType == IFNOT)
                                                                  {
                                                                    conflictMatchType = IF;
                                                                    conflictCaseId = 0;
                                                                  }
                                                                  printMatch(lookahead,
                                                                             node->k,
                                                                             0,
                                                                             conflictMatch,
                                                                             conflictMatchType,
                                                                             false,
                                                                             conflictCaseId,
                                                                             L"if");
                                                                  increaseIndent();
                                                                }
                                                                if (memoization)
                                                                {
                                                            #line 1405 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1076 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 1409 "PrintCLike.cpp"
  append(L"lk = ");
                                                            #line 1077 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 1413 "PrintCLike.cpp"
  append(L"memoized(");
                                                            #line 1078 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(conflictId));
                                                            #line 1417 "PrintCLike.cpp"
  append(L", ");
                                                            #line 1079 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 1421 "PrintCLike.cpp"
  append(L"e0)");
                                                            #line 1080 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 1425 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 1082 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                                  print(thiz());
                                                            #line 1431 "PrintCLike.cpp"
  append(L"lk == 0");
                                                            #line 1084 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  print(leftBrace());
                                                                  increaseIndent();
                                                                }
                                                                size_t caseId = 0;
                                                                size_t firstConflictCaseId = 0;
                                                                size_t lastConflictCaseId = 0;
                                                                for (NodeList::const_iterator i = cases.begin(); i != cases.end(); ++i)
                                                                {
                                                                  Node *c = *i;
                                                                  ++caseId;
                                                                  if (c->involvedInConflict)
                                                                  {
                                                                    lastConflictCaseId = caseId;
                                                                    if (firstConflictCaseId == 0)
                                                                    {
                                                                      firstConflictCaseId = caseId;
                                                                    }
                                                                  }
                                                                }

                                                                bool nestedTry = methodPrefix == methodPrefixTry;
                                                                int ncl = nestedConflictLevel(node);
                                                                caseId = 0;
                                                                for (NodeList::const_iterator i = cases.begin(); i != cases.end(); ++i)
                                                                {
                                                                  Node *c = *i;
                                                                  ++caseId;
                                                                  if (caseId == lastConflictCaseId)
                                                                  {
                                                                    if (nestedTry)
                                                                    {
                                                                      if (node->isChoice())
                                                                      {
                                                            #line 1468 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1119 "PrintCLike.cpp.template"
                                                                        print(thiz());
                                                            #line 1472 "PrintCLike.cpp"
  append(L"lk = -");
                                                            #line 1120 "PrintCLike.cpp.template"
                                                                        print(format.toString<wchar_t>(caseId));
                                                                        print(semicolon());
                                                                      }
                                                                      restoreContext(ncl);
                                                                      if (memoization)
                                                                      {
                                                            #line 1481 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1127 "PrintCLike.cpp.template"
                                                                        print(thiz());
                                                            #line 1485 "PrintCLike.cpp"
  append(L"memoize(");
                                                            #line 1128 "PrintCLike.cpp.template"
                                                                        print(format.toString<wchar_t>(conflictId));
                                                            #line 1489 "PrintCLike.cpp"
  append(L", e0");
                                                            #line 1129 "PrintCLike.cpp.template"
                                                                        print(L'A' + ncl);
                                                            #line 1493 "PrintCLike.cpp"
  append(L", -");
                                                            #line 1130 "PrintCLike.cpp.template"
                                                                        print(format.toString<wchar_t>(caseId));
                                                            #line 1497 "PrintCLike.cpp"
  append(L")");
                                                            #line 1131 "PrintCLike.cpp.template"
                                                                        print(semicolon());
                                                                      }
                                                                      if (node->isZeroOrMore() || node->isOneOrMore())
                                                                      {
                                                                        if (isScala())
                                                                        {
                                                            #line 1506 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1138 "PrintCLike.cpp.template"
                                                                          print(thiz());
                                                            #line 1510 "PrintCLike.cpp"
  append(L"lk = -");
                                                            #line 1139 "PrintCLike.cpp.template"
                                                                          print(format.toString<wchar_t>(caseId));
                                                                        }
                                                                        else
                                                                        {
                                                            #line 1517 "PrintCLike.cpp"
  append(L"\n");
  append(L"break");
                                                            #line 1144 "PrintCLike.cpp.template"
                                                                          print(semicolon());
                                                                        }
                                                                      }
                                                                    }
                                                                    else
                                                                    {
                                                            #line 1527 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1151 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 1531 "PrintCLike.cpp"
  append(L"lk = -");
                                                            #line 1152 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(caseId));
                                                                      print(semicolon());
                                                                    }
                                                                  }
                                                                  else if (c->involvedInConflict)
                                                                  {
                                                                    if (caseId == firstConflictCaseId)
                                                                    {
                                                                      saveContext(ncl);
                                                                    }
                                                                    if (! grammar->noThrow)
                                                                    {
                                                            #line 1546 "PrintCLike.cpp"
  append(L"\n");
  append(L"try");
                                                            #line 1165 "PrintCLike.cpp.template"
                                                                      if (isPython())
                                                                      {
                                                            #line 1552 "PrintCLike.cpp"
  append(L":");
                                                            #line 1167 "PrintCLike.cpp.template"
                                                                      }
                                                                      print(leftBrace());
                                                                      increaseIndent();
                                                                    }
                                                                    if (caseId != firstConflictCaseId)
                                                                    {
                                                                      restoreContext(ncl);
                                                                    }

                                                                    const wchar_t *m = methodPrefix;
                                                                    const wchar_t *v = variant;

                                                                    methodPrefix = methodPrefixTry;

                                                                    const char *flags = getenv("FLAGS");
                                                                    bool hack = flags && strchr(flags, 'H');

                                                                    if (! hack)
                                                                    {
                                                                      variant = L"";
                                                                    }

                                                                    int defaultLk;
                                                                    if (node->isChoice())
                                                                    {
                                                                      c->accept(*this);
                                                                      defaultLk = static_cast<Choice *>(node)->cases.size() + 1;
                                                                    }
                                                                    else
                                                                    {
                                                                      decreaseIndent();
                                                                      visitNodeList(c);
                                                                      increaseIndent();
                                                                      defaultLk = 2;
                                                                    }
                                                                    variant = v;
                                                                    methodPrefix = m;
                                                                    if (grammar->noThrow)
                                                                    {
                                                            #line 1594 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 1207 "PrintCLike.cpp.template"
                                                                      print(ifLeftParen());
                                                                      print(thiz());
                                                            #line 1600 "PrintCLike.cpp"
  append(L"viable");
                                                            #line 1209 "PrintCLike.cpp.template"
                                                                      print(ifRightParen());
                                                                      print(leftBrace());
                                                                      increaseIndent();
                                                                    }

                                                                    if (nestedTry)
                                                                    {
                                                                      if (memoization)
                                                                      {
                                                            #line 1612 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1219 "PrintCLike.cpp.template"
                                                                        print(thiz());
                                                            #line 1616 "PrintCLike.cpp"
  append(L"memoize(");
                                                            #line 1220 "PrintCLike.cpp.template"
                                                                        print(format.toString<wchar_t>(conflictId));
                                                            #line 1620 "PrintCLike.cpp"
  append(L", e0");
                                                            #line 1221 "PrintCLike.cpp.template"
                                                                        print(L'A' + ncl);
                                                            #line 1624 "PrintCLike.cpp"
  append(L", -");
                                                            #line 1222 "PrintCLike.cpp.template"
                                                                        print(format.toString<wchar_t>(caseId));
                                                            #line 1628 "PrintCLike.cpp"
  append(L")");
                                                            #line 1223 "PrintCLike.cpp.template"
                                                                        print(semicolon());
                                                                      }
                                                                      if (node->isChoice())
                                                                      {
                                                            #line 1635 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1228 "PrintCLike.cpp.template"
                                                                        print(thiz());
                                                            #line 1639 "PrintCLike.cpp"
  append(L"lk = -");
                                                            #line 1229 "PrintCLike.cpp.template"
                                                                        print(format.toString<wchar_t>(defaultLk));
                                                                        print(semicolon());
                                                                      }
                                                                      else if (node->isZeroOrMore() || node->isOneOrMore())
                                                                      {
                                                                        if (isScala())
                                                                        {
                                                            #line 1649 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1237 "PrintCLike.cpp.template"
                                                                          print(thiz());
                                                            #line 1653 "PrintCLike.cpp"
  append(L"lk = -3");
                                                            #line 1238 "PrintCLike.cpp.template"
                                                                        }
                                                                        else
                                                                        {
                                                            #line 1659 "PrintCLike.cpp"
  append(L"\n");
  append(L"continue;");
                                                            #line 1242 "PrintCLike.cpp.template"
                                                                        }
                                                                      }
                                                                    }
                                                                    else
                                                                    {
                                                            #line 1668 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1248 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 1672 "PrintCLike.cpp"
  append(L"lk = -");
                                                            #line 1249 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(caseId));
                                                                      print(semicolon());
                                                                    }

                                                                    decreaseIndent();
                                                                    if (grammar->noThrow)
                                                                    {
                                                            #line 1682 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1257 "PrintCLike.cpp.template"
                                                                      print(elseWithBraces());
                                                                    }
                                                                    else
                                                                    {
                                                                      print(rightBrace());
                                                                      if (isPython())
                                                                      {
                                                            #line 1692 "PrintCLike.cpp"
  append(L"\n");
  append(L"except ");
                                                            #line 1265 "PrintCLike.cpp.template"
                                                                        print(className.c_str());
                                                            #line 1697 "PrintCLike.cpp"
  append(L".ParseException:");
                                                            #line 1266 "PrintCLike.cpp.template"
                                                                      }
                                                                      else
                                                                      {
                                                            #line 1703 "PrintCLike.cpp"
  append(L"\n");
  append(L"catch ");
                                                            #line 1270 "PrintCLike.cpp.template"
                                                                        if (isScala())
                                                                        {
                                                            #line 1709 "PrintCLike.cpp"
  append(L"{\n");
  append(L"case _: ");
                                                            #line 1273 "PrintCLike.cpp.template"
                                                                          print(className.c_str());
                                                            #line 1714 "PrintCLike.cpp"
  append(L".ParseException =>");
                                                            #line 1274 "PrintCLike.cpp.template"
                                                                        }
                                                                        else
                                                                        {
                                                            #line 1720 "PrintCLike.cpp"
  append(L"(");
                                                            #line 1277 "PrintCLike.cpp.template"
                                                                          if (! isJavascript() && ! isTypescript() && ! isHaxe())
                                                                          {
                                                            #line 1725 "PrintCLike.cpp"
  append(L"ParseException");
                                                            #line 1279 "PrintCLike.cpp.template"
                                                                          }
                                                                          if (! isCSharp() && ! isJavascript() && ! isTypescript() && ! isHaxe())
                                                                          {
                                                            #line 1731 "PrintCLike.cpp"
  append(L" ");
                                                            #line 1282 "PrintCLike.cpp.template"
                                                                          }
                                                                          if (isJava() || isJavascript() || isTypescript() || isHaxe())
                                                                          {
                                                                            print(L"p");
                                                                            print(format.toString<wchar_t>(caseId));
                                                                            print(L'A' + ncl);
                                                                            if (isHaxe())
                                                                            {
                                                            #line 1742 "PrintCLike.cpp"
  append(L": ParseException");
                                                            #line 1290 "PrintCLike.cpp.template"
                                                                            }
                                                                          }
                                                                          else if (isCpp())
                                                                          {
                                                            #line 1749 "PrintCLike.cpp"
  append(L"&");
                                                            #line 1294 "PrintCLike.cpp.template"
                                                                          }
                                                            #line 1753 "PrintCLike.cpp"
  append(L")");
                                                            #line 1295 "PrintCLike.cpp.template"
                                                                          print(leftBrace());
                                                                        }
                                                                      }
                                                                    }
                                                                    increaseIndent();
                                                                  }
                                                                }

                                                                caseId = 0;
                                                                for (NodeList::const_iterator i = cases.begin(); i != cases.end(); ++i)
                                                                {
                                                                  Node *c = *i;
                                                                  ++caseId;
                                                                  if (c->involvedInConflict && caseId != lastConflictCaseId)
                                                                  {
                                                                    decreaseIndent();
                                                                    print(rightBrace());
                                                                  }
                                                                }
                                                                if (! nestedTry)
                                                                {
                                                                  restoreContext(ncl);
                                                                  if (memoization)
                                                                  {
                                                            #line 1780 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1320 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 1784 "PrintCLike.cpp"
  append(L"memoize(");
                                                            #line 1321 "PrintCLike.cpp.template"
                                                                    print(format.toString<wchar_t>(conflictId));
                                                            #line 1788 "PrintCLike.cpp"
  append(L", ");
                                                            #line 1322 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 1792 "PrintCLike.cpp"
  append(L"e0, ");
                                                            #line 1323 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 1796 "PrintCLike.cpp"
  append(L"lk)");
                                                            #line 1324 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                                }
                                                                else if (node->isOptional())
                                                                {
                                                            #line 1804 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1330 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 1808 "PrintCLike.cpp"
  append(L"lk = -2");
                                                            #line 1331 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                if (memoization)
                                                                {
                                                                  decreaseIndent();
                                                                  print(rightBrace());
                                                                }
                                                                if (! conflictMatch.empty())
                                                                {
                                                                  decreaseIndent();
                                                                  if (! (node->k == 1 && (lookahead == 0 || lookahead->getDpi() < 0)))
                                                                  {
                                                                    print(rightBrace());
                                                                  }
                                                                  else
                                                                  {
                                                            #line 1827 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1348 "PrintCLike.cpp.template"
                                                                    print(elseWithBraces());
                                                            #line 1831 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1350 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 1836 "PrintCLike.cpp"
  append(L"lk = ");
                                                            #line 1351 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 1840 "PrintCLike.cpp"
  append(L"l1");
                                                            #line 1352 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                    print(rightBrace());
                                                                  }
                                                                }
                                                              }
                                                            }

                                                            void PrintCLike::visitChoice(Choice *node)
                                                            {
                                                              Trace("PrintCLike::visitChoice");

                                                              printLookahead(node->k, *grammar->epsilon, 1, node->getLookahead(), node->findsLookahead);
                                                              printASICall(node);
                                                              printBacktracking(node,
                                                                                node->getLookahead(),
                                                                                node->conflictCaseId,
                                                                                node->conflictId,
                                                                                node->cases);
                                                              size_t s = size();
                                                              if (isScala())
                                                              {
                                                                if (node->k == 1 && node->conflicts(node->k) == 0 && node->getLookahead()->getDpi() < 0)
                                                                {
                                                            #line 1866 "PrintCLike.cpp"
  append(L"\n");
  append(L"l1 match");
                                                            #line 1376 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 1873 "PrintCLike.cpp"
  append(L"\n");
  append(L"lk match");
                                                            #line 1380 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              else if (! isPython())
                                                              {
                                                            #line 1881 "PrintCLike.cpp"
  append(L"\n");
  append(L"switch ");
                                                            #line 1385 "PrintCLike.cpp.template"
                                                                print(ifLeftParen());
                                                                print(thiz());
                                                                if (node->k == 1 && node->conflicts(node->k) == 0 && node->getLookahead()->getDpi() < 0)
                                                                {
                                                                  print(token());
                                                                }
                                                                else
                                                                {
                                                                  print(tokenSequence());
                                                                }
                                                                print(ifRightParen());
                                                              }
                                                              print(leftBrace());

                                                              Node *defaultCase = 0;
                                                              size_t caseId = 0;
                                                              for (NodeList::iterator i = node->cases.begin(); i != node->cases.end(); ++i)
                                                              {
                                                                Node *c = *i;
                                                                ++caseId;
                                                                MatchType matchType;
                                                                c->getMatch(matchType);
                                                                if (matchType == DEFAULT)
                                                                {
                                                                  defaultCase = c;
                                                                }
                                                                else
                                                                {
                                                                  int backtrackedCaseId = c->involvedInConflict ? caseId : 0;
                                                                  printCase(node->getLookahead(), node->k, c, backtrackedCaseId);
                                                                }
                                                              }
                                                              bool nestedTry = node->conflicts(node->k)
                                                                            && methodPrefix == methodPrefixTry;
                                                              if (nestedTry)
                                                              {
                                                                if (isPython())
                                                                {
                                                            #line 1923 "PrintCLike.cpp"
  append(L"\n");
  append(L"elif self.");
                                                            #line 1424 "PrintCLike.cpp.template"
                                                                  if (node->k == 1 && node->conflicts(node->k) == 0 && node->getLookahead()->getDpi() < 0)
                                                                  {
                                                                    print(token());
                                                                  }
                                                                  else
                                                                  {
                                                                    print(tokenSequence());
                                                                  }
                                                            #line 1935 "PrintCLike.cpp"
  append(L" == -");
                                                            #line 1432 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(node->cases.size() + 1));
                                                            #line 1939 "PrintCLike.cpp"
  append(L":\n");
  append(L"  pass");
                                                            #line 1434 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 1946 "PrintCLike.cpp"
  append(L"\n");
  append(L"case -");
                                                            #line 1438 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(node->cases.size() + 1));
                                                                  if (isScala())
                                                                  {
                                                            #line 1953 "PrintCLike.cpp"
  append(L" =>");
                                                            #line 1441 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isHaxe())
                                                                  {
                                                            #line 1959 "PrintCLike.cpp"
  append(L":");
                                                            #line 1444 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 1965 "PrintCLike.cpp"
  append(L":");
                                                            #line 1447 "PrintCLike.cpp.template"
                                                                    if (! isGo())
                                                                    {
                                                            #line 1970 "PrintCLike.cpp"
  append(L"\n");
  append(L"  break");
                                                            #line 1450 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                                    }
                                                                  }
                                                                }
                                                              }
                                                              if (! isPython())
                                                              {
                                                                printCase(node->getLookahead(), node->k, defaultCase, 0);
                                                                print(rightBrace());
                                                              }
                                                              else if (s != size())
                                                              {
                                                            #line 1986 "PrintCLike.cpp"
  append(L"\n");
  append(L"else:");
                                                            #line 1463 "PrintCLike.cpp.template"
                                                                printCase(node->getLookahead(), node->k, defaultCase, 0);
                                                              }
                                                              else
                                                              {
                                                                decreaseIndent();
                                                                printCase(node->getLookahead(), node->k, defaultCase, 0);
                                                                increaseIndent();
                                                              }
                                                            }

                                                            void PrintCLike::visitProduction(Production *node)
                                                            {
                                                              Trace("PrintCLike::visitProduction");

                                                              if (! isGo())
                                                                increaseIndent();
                                                              loopId = 0;
                                                              WString functionName(methodPrefix);
                                                              functionName.append(Format::acceptableName<WString>(node->name));
                                                              if (isGo() && node->isStartSymbol())
                                                              {
                                                            #line 2011 "PrintCLike.cpp"
  append(L"\n");
  append(L"func (this *");
                                                            #line 1485 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 2016 "PrintCLike.cpp"
  append(L") ");
                                                            #line 1486 "PrintCLike.cpp.template"
                                                                functionName[0] = towupper(functionName[0]);
                                                                print(functionName.c_str());
                                                            #line 2021 "PrintCLike.cpp"
  append(L"() (pe *ParseError) {\n");
  append(L"  defer func() {\n");
  append(L"    r := recover()\n");
  append(L"    if r != nil {\n");
  append(L"      e, isParseError := r.(*ParseError)\n");
  append(L"      if isParseError {\n");
  append(L"        pe = e\n");
  append(L"      }\n");
  append(L"    }\n");
  append(L"  }()\n");
                                                            #line 1498 "PrintCLike.cpp.template"
                                                              }
                                                              else
                                                              {
                                                                openMethod(voidType(), L"", functionName.c_str(), L"");
                                                                print(leftBrace());
                                                              }
                                                              if (isLrParser)
                                                              {
                                                                if (! useGlr)
                                                                {
                                                            #line 2043 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1509 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 2048 "PrintCLike.cpp"
  append(L"top = -1");
                                                            #line 1510 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                            #line 2053 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1513 "PrintCLike.cpp.template"
                                                                if (useGlr && ! isCpp())
                                                                {
                                                                  print(thiz());
                                                            #line 2060 "PrintCLike.cpp"
  append(L"thread = ");
                                                            #line 1516 "PrintCLike.cpp.template"
                                                                }
                                                                print(thiz());
                                                            #line 2065 "PrintCLike.cpp"
  append(L"parse(");
                                                            #line 1518 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(node->nonterminalCode));
                                                            #line 2069 "PrintCLike.cpp"
  append(L", ");
                                                            #line 1519 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>((*grammar->states)[node->state]->getStateId()));
                                                                if (tree)
                                                                {
                                                            #line 2075 "PrintCLike.cpp"
  append(L", ");
                                                            #line 1522 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 2079 "PrintCLike.cpp"
  append(L"eventHandler");
                                                            #line 1523 "PrintCLike.cpp.template"
                                                                }
                                                                if (useGlr)
                                                                {
                                                            #line 2085 "PrintCLike.cpp"
  append(L", ");
                                                            #line 1526 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 2089 "PrintCLike.cpp"
  append(L"thread");
                                                            #line 1527 "PrintCLike.cpp.template"
                                                                }
                                                            #line 2093 "PrintCLike.cpp"
  append(L")");
                                                            #line 1528 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                              }
                                                              else
                                                              {
                                                                if (trace)
                                                                {
                                                            #line 2102 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1535 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 2107 "PrintCLike.cpp"
  append(L"traceNonterminal(");
                                                            #line 1536 "PrintCLike.cpp.template"
                                                                  print(stringIntroducer());
                                                            #line 2111 "PrintCLike.cpp"
  append(L"\"");
                                                            #line 1537 "PrintCLike.cpp.template"
                                                                  print(methodPrefix, wcslen(methodPrefix) - 1);
                                                            #line 2115 "PrintCLike.cpp"
  append(L"\", ");
                                                            #line 1538 "PrintCLike.cpp.template"
                                                                  print(stringIntroducer());
                                                            #line 2119 "PrintCLike.cpp"
  append(L"\"start\", ");
                                                            #line 1539 "PrintCLike.cpp.template"
                                                                  print(stringIntroducer());
                                                            #line 2123 "PrintCLike.cpp"
  append(L"\"");
                                                            #line 1540 "PrintCLike.cpp.template"
                                                                  print(node->name);
                                                            #line 2127 "PrintCLike.cpp"
  append(L"\")");
                                                            #line 1541 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                if (tree && methodPrefix != methodPrefixTry)
                                                                {
                                                            #line 2134 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1546 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 2139 "PrintCLike.cpp"
  append(L"eventHandler");
                                                            #line 1547 "PrintCLike.cpp.template"
                                                                  print(arrow());
                                                                  if (isGo())
                                                                  {
                                                            #line 2145 "PrintCLike.cpp"
  append(L"S");
                                                            #line 1550 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 2151 "PrintCLike.cpp"
  append(L"s");
                                                            #line 1553 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 2155 "PrintCLike.cpp"
  append(L"tartNonterminal(");
                                                            #line 1554 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(node->nonterminalCode));
                                                            #line 2159 "PrintCLike.cpp"
  append(L", ");
                                                            #line 1555 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 2163 "PrintCLike.cpp"
  append(L"e0)");
                                                            #line 1556 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                visitNodeList(node->firstChild);

                                                                if (tree && methodPrefix != methodPrefixTry)
                                                                {
                                                            #line 2172 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1563 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 2177 "PrintCLike.cpp"
  append(L"eventHandler");
                                                            #line 1564 "PrintCLike.cpp.template"
                                                                  print(arrow());
                                                                  if (isGo())
                                                                  {
                                                            #line 2183 "PrintCLike.cpp"
  append(L"E");
                                                            #line 1567 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 2189 "PrintCLike.cpp"
  append(L"e");
                                                            #line 1570 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 2193 "PrintCLike.cpp"
  append(L"ndNonterminal(");
                                                            #line 1571 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(node->nonterminalCode));
                                                            #line 2197 "PrintCLike.cpp"
  append(L", ");
                                                            #line 1572 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 2201 "PrintCLike.cpp"
  append(L"e0)");
                                                            #line 1573 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                if (trace)
                                                                {
                                                            #line 2208 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1578 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 2213 "PrintCLike.cpp"
  append(L"traceNonterminal(");
                                                            #line 1579 "PrintCLike.cpp.template"
                                                                  print(stringIntroducer());
                                                            #line 2217 "PrintCLike.cpp"
  append(L"\"");
                                                            #line 1580 "PrintCLike.cpp.template"
                                                                  print(methodPrefix, wcslen(methodPrefix) - 1);
                                                            #line 2221 "PrintCLike.cpp"
  append(L"\", ");
                                                            #line 1581 "PrintCLike.cpp.template"
                                                                  print(stringIntroducer());
                                                            #line 2225 "PrintCLike.cpp"
  append(L"\"end\", ");
                                                            #line 1582 "PrintCLike.cpp.template"
                                                                  print(stringIntroducer());
                                                            #line 2229 "PrintCLike.cpp"
  append(L"\"");
                                                            #line 1583 "PrintCLike.cpp.template"
                                                                  print(node->name);
                                                            #line 2233 "PrintCLike.cpp"
  append(L"\")");
                                                            #line 1584 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                              }
                                                              if (node->isStartSymbol())
                                                              {
                                                                printFlush(1);
                                                              }
                                                              if (isGo() && node->isStartSymbol())
                                                              {
                                                            #line 2245 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return nil");
                                                            #line 1594 "PrintCLike.cpp.template"
                                                              }
                                                              print(rightBrace());
                                                              if ((isJavascript()  && ! isTypescript()) && node->isStartSymbol())
                                                              {
                                                            #line 2253 "PrintCLike.cpp"
  append(L";");
                                                            #line 1598 "PrintCLike.cpp.template"
                                                              }
                                                            #line 2257 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1600 "PrintCLike.cpp.template"
                                                              if (! isGo())
                                                                decreaseIndent();
                                                            }

                                                            void PrintCLike::visitRef(Ref *node)
                                                            {
                                                              Trace("PrintCLike::visitRef");

                                                              printLookahead(1, *grammar->epsilon, 1, node->getLookahead(), node->findsLookahead);
                                                              printASICall(node);
                                                              if (node->lexical)
                                                              {
                                                                printConsume(node->lexical->tokenCode);
                                                              }
                                                              else
                                                              {
                                                                if (   node->whitespaceAllowance == IMPLICIT
                                                                    && methodPrefix != methodPrefixTry
                                                                    && tree)
                                                                {
                                                            #line 2280 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1621 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 2284 "PrintCLike.cpp"
  append(L"whitespace");
                                                            #line 1622 "PrintCLike.cpp.template"
                                                                  if (! isScala())
                                                                  {
                                                            #line 2289 "PrintCLike.cpp"
  append(L"()");
                                                            #line 1624 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(semicolon());
                                                                }
                                                                if (   hasBacktracking
                                                                    && grammar->noThrow
                                                                    && methodPrefix == methodPrefixTry)
                                                                {
                                                            #line 2299 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 1632 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                                  print(thiz());
                                                            #line 2305 "PrintCLike.cpp"
  append(L"viable");
                                                            #line 1634 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  print(leftBrace());
                                                                  increaseIndent();
                                                                }
                                                            #line 2312 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1639 "PrintCLike.cpp.template"
                                                                if (isJavascript()
                                                                 && methodPrefix != methodPrefixTry
                                                                 && node->nonTerminal->isStartSymbol())
                                                                {
                                                                  print(L"thisParser.");
                                                                }
                                                                else
                                                                {
                                                                  print(thiz());
                                                                }
                                                                if (isGo() && node->nonTerminal->isStartSymbol())
                                                                {
                                                                  print(towupper(methodPrefix[0]));
                                                                }
                                                                else
                                                                {
                                                                  print(methodPrefix[0]);
                                                                }
                                                                print(methodPrefix + 1);
                                                                print(Format::acceptableName<WString>(node->name).c_str());
                                                                if (! isScala())
                                                                {
                                                            #line 2337 "PrintCLike.cpp"
  append(L"()");
                                                            #line 1661 "PrintCLike.cpp.template"
                                                                }
                                                                print(semicolon());
                                                                if (   hasBacktracking
                                                                    && grammar->noThrow
                                                                    && methodPrefix == methodPrefixTry)
                                                                {
                                                                  decreaseIndent();
                                                                  print(rightBrace());
                                                                }
                                                              }
                                                            }

                                                            void PrintCLike::visitString(String *node)
                                                            {
                                                              Trace("PrintCLike::visitString");

                                                              printLookahead(1, *grammar->epsilon, 1, node->getLookahead(), node->findsLookahead);
                                                              printASICall(node);
                                                              printConsume(node->lexical->tokenCode);
                                                            }

                                                            void PrintCLike::visitProcessingInstruction(ProcessingInstruction *node)
                                                            {
                                                              Trace("PrintCLike::visitProcessingInstruction");

                                                              if (variant != 0 && wcscmp(node->target, variant) == 0)
                                                              {
                                                            #line 2367 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1689 "PrintCLike.cpp.template"
                                                                int spaces = isPython() ? 0 : Math::max(0, static_cast<int>(piIndent) - getIndent());
                                                                print(spaces, L" ");
                                                                print(lineCommentPrefix());
                                                            #line 2373 "PrintCLike.cpp"
  append(L"line ");
                                                            #line 1692 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(node->line));
                                                            #line 2377 "PrintCLike.cpp"
  append(L" \"");
                                                            #line 1693 "PrintCLike.cpp.template"
                                                                print(node->fileName);
                                                            #line 2381 "PrintCLike.cpp"
  append(L"\"\n");
                                                            #line 1695 "PrintCLike.cpp.template"
                                                                print(spaces, L" ");
                                                                wchar_t *reIndented = format.reIndent(node->content, spaces);
                                                                print(reIndented);
                                                            #line 2387 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1699 "PrintCLike.cpp.template"
                                                                free(reIndented);
                                                                print(spaces, L" ");
                                                                print(lineCommentPrefix());
                                                            #line 2393 "PrintCLike.cpp"
  append(L"line ");
                                                            #line 1702 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(lineNo + 1));
                                                            #line 2397 "PrintCLike.cpp"
  append(L" \"");
                                                            #line 1703 "PrintCLike.cpp.template"
                                                                print(wFileName.c_str());
                                                            #line 2401 "PrintCLike.cpp"
  append(L"\"");
                                                            #line 1704 "PrintCLike.cpp.template"
                                                              }
                                                            }

                                                            void PrintCLike::printProlog()
                                                            {
                                                              Trace("PrintCLike::printProlog");

                                                              if (! isGo())
                                                                increaseIndent();
                                                              if (isJavascript())
                                                              {
                                                            #line 2415 "PrintCLike.cpp"
  append(L"\n");
  append(L"function init(source");
                                                            #line 1716 "PrintCLike.cpp.template"
                                                                if (noLexer)
                                                                {
                                                            #line 2421 "PrintCLike.cpp"
  append(L", l");
                                                            #line 1718 "PrintCLike.cpp.template"
                                                                }
                                                                if (tree)
                                                                {
                                                            #line 2427 "PrintCLike.cpp"
  append(L", parsingEventHandler");
                                                            #line 1721 "PrintCLike.cpp.template"
                                                                }
                                                            #line 2431 "PrintCLike.cpp"
  append(L")");
                                                            #line 1722 "PrintCLike.cpp.template"
                                                              }
                                                              else
                                                              {
                                                                WString args(isJava() ? (codepoints ? L"int[] " : L"CharSequence ") : isTypescript() ? L"string " : stringType());
                                                                args += L"source";
                                                                if (noLexer) args += L", Lexer l";
                                                                if (tree)
                                                                {
                                                                  args += L", ";
                                                                  if (isScala()) args += staticPrefix();
                                                                  args += isLrParser
                                                                        ? L"BottomUpEventHandler"
                                                                        : isTypescript()
                                                                        ? L"ParsingEventHandler"
                                                                        : L"EventHandler";
                                                                  args += L" ";
                                                                  if (isCpp()) args += L"*";
                                                                  args += L"parsingEventHandler";
                                                                }
                                                                if (isJava() && codepoints)
                                                                {
                                                                  WString charSequenceArgs(L"CharSequence source");
                                                                  if (tree)
                                                                  {
                                                                    charSequenceArgs += isLrParser
                                                                                      ? L", BottomUpEventHandler parsingEventHandler"
                                                                                      : L", EventHandler parsingEventHandler";
                                                                  }
                                                                  openMethod(voidType(), L"", L"initialize", charSequenceArgs.c_str());
                                                                  print(leftBrace());
                                                            #line 2464 "PrintCLike.cpp"
  append(L"\n");
  append(L"  initialize(source.codePoints().toArray()");
                                                            #line 1753 "PrintCLike.cpp.template"
                                                                  if (tree)
                                                                  {
                                                            #line 2470 "PrintCLike.cpp"
  append(L", parsingEventHandler");
                                                            #line 1755 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 2474 "PrintCLike.cpp"
  append(L");");
                                                            #line 1756 "PrintCLike.cpp.template"
                                                                  print(rightBrace());
                                                            #line 2478 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1758 "PrintCLike.cpp.template"
                                                                }
                                                                openMethod(voidType(), L"", L"initialize", args.c_str());
                                                              }
                                                              print(leftBrace());
                                                              if (tree)
                                                              {
                                                            #line 2487 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1765 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 2492 "PrintCLike.cpp"
  append(L"eventHandler = parsingEventHandler");
                                                            #line 1766 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                              }
                                                            #line 2497 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1769 "PrintCLike.cpp.template"
                                                              print(thiz());
                                                            #line 2502 "PrintCLike.cpp"
  append(L"input = ");
                                                            #line 1770 "PrintCLike.cpp.template"
                                                              if (isHaxe())
                                                              {
                                                            #line 2507 "PrintCLike.cpp"
  append(L"Bytes.ofString(source)");
                                                            #line 1772 "PrintCLike.cpp.template"
                                                              }
                                                              else
                                                              {
                                                            #line 2513 "PrintCLike.cpp"
  append(L"source");
                                                            #line 1775 "PrintCLike.cpp.template"
                                                              }
                                                              print(semicolon());
                                                              if (noLexer)
                                                              {
                                                            #line 2520 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1780 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 2525 "PrintCLike.cpp"
  append(L"lexer = l");
                                                            #line 1781 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 2529 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1783 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 2534 "PrintCLike.cpp"
  append(L"lexer.reset(input)");
                                                            #line 1784 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                              }
                                                              else if (isGo() || isPython())
                                                              {
                                                            #line 2541 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1789 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 2546 "PrintCLike.cpp"
  append(L"size = len(source)");
                                                            #line 1790 "PrintCLike.cpp.template"
                                                              }
                                                              else if (! isCpp())
                                                              {
                                                            #line 2552 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1794 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 2557 "PrintCLike.cpp"
  append(L"size = source.");
                                                            #line 1795 "PrintCLike.cpp.template"
                                                                print(isCSharp() ? L"L" : L"l");
                                                            #line 2561 "PrintCLike.cpp"
  append(L"ength");
                                                            #line 1796 "PrintCLike.cpp.template"
                                                                if (! isJavascript() && ! isTypescript() && ! isScala() && ! isHaxe() && ! isCSharp() && ! (isJava() && codepoints))
                                                                {
                                                            #line 2566 "PrintCLike.cpp"
  append(L"()");
                                                            #line 1798 "PrintCLike.cpp.template"
                                                                }
                                                                print(semicolon());
                                                              }
                                                              if (! interfaceName.empty() && useGlr)
                                                              {
                                                            #line 2574 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1804 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                                print(isGo() ? L"R" : L"r");
                                                            #line 2580 "PrintCLike.cpp"
  append(L"eset()");
                                                            #line 1806 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                print(rightBrace());
                                                            #line 2585 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1809 "PrintCLike.cpp.template"
                                                                openMethod(voidType(), L"", L"reset", L"");
                                                                print(leftBrace());
                                                              }
                                                              if (isLrParser && ! useGlr)
                                                              {
                                                                if (isPython())
                                                                {
                                                            #line 2595 "PrintCLike.cpp"
  append(L"\n");
  append(L"  self.iStack = [0 for _ in range(192)]");
                                                            #line 1817 "PrintCLike.cpp.template"
                                                                }
                                                                else if (isGo())
                                                                {
                                                            #line 2602 "PrintCLike.cpp"
  append(L"\n");
  append(L"  this.iStack = make([]int, 192)\n");
  append(L"  this.top = -1");
                                                            #line 1822 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              if (useGlr)
                                                              {
                                                            #line 2611 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1827 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 2616 "PrintCLike.cpp"
  append(L"maxId = 0");
                                                            #line 1828 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 2620 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1830 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 2625 "PrintCLike.cpp"
  append(L"thread = ");
                                                            #line 1831 "PrintCLike.cpp.template"
                                                                if (isScala())
                                                                {
                                                            #line 2630 "PrintCLike.cpp"
  append(L"new ");
                                                            #line 1833 "PrintCLike.cpp.template"
                                                                  print(className.c_str());
                                                            #line 2634 "PrintCLike.cpp"
  append(L".ParsingThread");
                                                            #line 1834 "PrintCLike.cpp.template"
                                                                }
                                                                else if (isPython())
                                                                {
                                                                  print(className.c_str());
                                                            #line 2641 "PrintCLike.cpp"
  append(L".ParsingThread()");
                                                            #line 1838 "PrintCLike.cpp.template"
                                                                }
                                                                else if (isGo())
                                                                {
                                                            #line 2647 "PrintCLike.cpp"
  append(L"new(ParsingThread)");
                                                            #line 1841 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 2653 "PrintCLike.cpp"
  append(L"new ParsingThread()");
                                                            #line 1844 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                if (isCSharp() || isCpp() || isHaxe() || isScala() || isTypescript() || isGo() || isPython())
                                                                {
                                                            #line 2660 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1849 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 2665 "PrintCLike.cpp"
  append(L"thread");
                                                            #line 1850 "PrintCLike.cpp.template"
                                                                  print(arrow());
                                                            #line 2669 "PrintCLike.cpp"
  append(L"parser = ");
                                                            #line 1851 "PrintCLike.cpp.template"
                                                                  if (isPython())
                                                                  {
                                                            #line 2674 "PrintCLike.cpp"
  append(L"self");
                                                            #line 1853 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 2680 "PrintCLike.cpp"
  append(L"this");
                                                            #line 1856 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(semicolon());
                                                                }
                                                            #line 2686 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1860 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 2691 "PrintCLike.cpp"
  append(L"thread");
                                                            #line 1861 "PrintCLike.cpp.template"
                                                                print(arrow());
                                                              }
                                                              else
                                                              {
                                                            #line 2698 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 1866 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                              }
                                                              print(isGo() ? L"R" : L"r");
                                                            #line 2705 "PrintCLike.cpp"
  append(L"eset(0, 0, 0)");
                                                            #line 1869 "PrintCLike.cpp.template"
                                                              print(semicolon());
                                                              print(rightBrace());
                                                            #line 2710 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 1872 "PrintCLike.cpp.template"
                                                              if (! isGo())
                                                                decreaseIndent();
                                                              if (! useGlr)
                                                              {
                                                                printInitializer();
                                                              }
                                                              if (! isGo())
                                                                increaseIndent();
                                                              if (isJavascript())
                                                              {
                                                            #line 2723 "PrintCLike.cpp"
  append(L"\n");
  append(L"this.reset = function(l, b, e)\n");
  append(L"{\n");
  append(L"  ");
                                                            #line 1885 "PrintCLike.cpp.template"
                                                                if (useGlr)
                                                                {
                                                            #line 2731 "PrintCLike.cpp"
  append(L"thread.");
                                                            #line 1887 "PrintCLike.cpp.template"
                                                                }
                                                            #line 2735 "PrintCLike.cpp"
  append(L"reset(l, b, e);\n");
  append(L"};\n");
                                                            #line 1890 "PrintCLike.cpp.template"
                                                                openMethod(L"static ", stringType(), L"getOffendingToken", L"ParseException e");
                                                                print(leftBrace());
                                                            #line 2741 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var o = e.getOffending();\n");
  append(L"  return o >= 0 ? ");
                                                            #line 1894 "PrintCLike.cpp.template"
                                                                print(staticPrefix());
                                                            #line 2747 "PrintCLike.cpp"
  append(L"TOKEN[o] : ");
                                                            #line 1895 "PrintCLike.cpp.template"
                                                                print(nullPtr());
                                                            #line 2751 "PrintCLike.cpp"
  append(L";\n");
  append(L"};\n");
                                                            #line 1898 "PrintCLike.cpp.template"
                                                                if (tree)
                                                                {
                                                            #line 2757 "PrintCLike.cpp"
  append(L"\n");
  append(L"this.getTerminalName = function(id)\n");
  append(L"{\n");
  append(L"  return ");
                                                            #line 1903 "PrintCLike.cpp.template"
                                                                  print(staticPrefix());
                                                            #line 2764 "PrintCLike.cpp"
  append(L"TOKEN[id];\n");
  append(L"};\n");
  append(L"\n");
  append(L"this.getNonterminalName = function(id)\n");
  append(L"{\n");
  append(L"  return ");
                                                            #line 1909 "PrintCLike.cpp.template"
                                                                  printSyntheticNamePrefix();
                                                                  print(staticPrefix());
                                                            #line 2774 "PrintCLike.cpp"
  append(L"NONTERMINAL[id]");
                                                            #line 1911 "PrintCLike.cpp.template"
                                                                  printSyntheticNameSuffix();
                                                            #line 2778 "PrintCLike.cpp"
  append(L";\n");
  append(L"};\n");
                                                            #line 1914 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              else if (isTypescript())
                                                              {
                                                                if (useGlr)
                                                                {
                                                            #line 2788 "PrintCLike.cpp"
  append(L"\n");
  append(L"public reset(l: number, b: number, e: number)\n");
  append(L"{\n");
  append(L"  this.thread.reset(l, b, e);\n");
  append(L"}\n");
                                                            #line 1925 "PrintCLike.cpp.template"
                                                                }
                                                            #line 2796 "PrintCLike.cpp"
  append(L"\n");
  append(L"getOffendingToken(e: ParseException)\n");
  append(L"{");
  append(L"\n");
  append(L"  var o = e.getOffending();\n");
  append(L"  return o >= 0 ? Parser.TOKEN[o] : ");
                                                            #line 1931 "PrintCLike.cpp.template"
                                                                print(nullPtr());
                                                            #line 2805 "PrintCLike.cpp"
  append(L";\n");
  append(L"}\n");
                                                            #line 1934 "PrintCLike.cpp.template"
                                                                if (tree)
                                                                {
                                                            #line 2811 "PrintCLike.cpp"
  append(L"\n");
  append(L"public static getTerminalName(id: number): string\n");
  append(L"{\n");
  append(L"  return Parser.TOKEN[id];\n");
  append(L"}\n");
  append(L"\n");
  append(L"public static getNonterminalName(id: number): string\n");
  append(L"{\n");
  append(L"  return ");
                                                            #line 1944 "PrintCLike.cpp.template"
                                                                  printSyntheticNamePrefix();
                                                            #line 2823 "PrintCLike.cpp"
  append(L"Parser.NONTERMINAL[id]");
                                                            #line 1945 "PrintCLike.cpp.template"
                                                                  printSyntheticNameSuffix();
                                                            #line 2827 "PrintCLike.cpp"
  append(L";\n");
  append(L"}\n");
                                                            #line 1948 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              else if (isScala())
                                                              {
                                                              }
                                                              else if (isGo())
                                                              {
                                                            #line 2838 "PrintCLike.cpp"
  append(L"\n");
  append(L"func GetOffendingToken(e ParseError) string {\n");
  append(L"  if e.GetOffending() < 0 {\n");
  append(L"    return \"\"\n");
  append(L"  } else {\n");
  append(L"    return ");
                                                            #line 1960 "PrintCLike.cpp.template"
                                                                print(tokenTableName());
                                                            #line 2847 "PrintCLike.cpp"
  append(L"[e.GetOffending()]\n");
  append(L"  }\n");
  append(L"}\n");
                                                            #line 1964 "PrintCLike.cpp.template"
                                                                if (tree)
                                                                {
                                                            #line 2854 "PrintCLike.cpp"
  append(L"\n");
  append(L"func GetTerminalName(id int) string {\n");
  append(L"  return TOKEN[id]\n");
  append(L"}\n");
  append(L"\n");
  append(L"func GetNonterminalName(id int) string {");
                                                            #line 1971 "PrintCLike.cpp.template"
                                                                  if (rejectsAmbiguity())
                                                                  {
                                                            #line 2864 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if id < 0 {\n");
  append(L"    return [...]string{\"ALTERNATIVE\", \"AMBIGUOUS\", \"UNAMBIGUOUS\"}[-2 - id]\n");
  append(L"  }");
                                                            #line 1976 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 2871 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return NONTERMINAL[id]\n");
  append(L"}\n");
                                                            #line 1980 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              else if (isPython())
                                                              {
                                                            #line 2880 "PrintCLike.cpp"
  append(L"\n");
  append(L"@staticmethod\n");
  append(L"def getOffendingToken(e):\n");
  append(L"  if e.getOffending() < 0:\n");
  append(L"    return \"\"\n");
  append(L"  else:\n");
  append(L"    return ");
                                                            #line 1990 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 2890 "PrintCLike.cpp"
  append(L".TOKEN[e.getOffending()]\n");
                                                            #line 1992 "PrintCLike.cpp.template"
                                                                if (tree)
                                                                {
                                                            #line 2895 "PrintCLike.cpp"
  append(L"\n");
  append(L"@staticmethod\n");
  append(L"def getTerminalName(id):\n");
  append(L"  return ");
                                                            #line 1997 "PrintCLike.cpp.template"
                                                                  print(className.c_str());
                                                            #line 2902 "PrintCLike.cpp"
  append(L".TOKEN[id]\n");
  append(L"\n");
  append(L"@staticmethod\n");
  append(L"def getNonterminalName(id):\n");
  append(L"  return ");
                                                            #line 2002 "PrintCLike.cpp.template"
                                                                  printSyntheticNamePrefix();
                                                                  print(className.c_str());
                                                            #line 2911 "PrintCLike.cpp"
  append(L".NONTERMINAL[id]");
                                                            #line 2004 "PrintCLike.cpp.template"
                                                                  printSyntheticNameSuffix();
                                                            #line 2915 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 2006 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              else
                                                              {
                                                                if (isJava() && useGlr)
                                                                {
                                                            #line 2924 "PrintCLike.cpp"
  append(L"\n");
  append(L"public void reset(int l, int b, int e)\n");
  append(L"{\n");
  append(L"  thread.reset(l, b, e);\n");
  append(L"}\n");
                                                            #line 2017 "PrintCLike.cpp.template"
                                                                }
                                                                openMethod(stringType(), L"static ", L"getOffendingToken", L"ParseException e");
                                                                print(leftBrace());
                                                            #line 2934 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return e.getOffending() < 0 ? ");
                                                            #line 2021 "PrintCLike.cpp.template"
                                                                print(nullPtr());
                                                            #line 2939 "PrintCLike.cpp"
  append(L" : TOKEN[e.getOffending()];");
                                                            #line 2022 "PrintCLike.cpp.template"
                                                                print(rightBrace());
                                                            #line 2943 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 2024 "PrintCLike.cpp.template"
                                                                if (tree)
                                                                {
                                                                  bool sharedNames = isJava() && ! interfaceName.empty();
                                                                  if (sharedNames && ! (grammar->basex && ! hasProlog))
                                                                  {
                                                            #line 2951 "PrintCLike.cpp"
  append(L"\n");
  append(L"private ");
                                                            #line 2030 "PrintCLike.cpp.template"
                                                                    print(className.c_str());
                                                            #line 2956 "PrintCLike.cpp"
  append(L"()\n");
  append(L"{\n");
  append(L"  // used for obtaining the names, when the parser is not instantiated yet\n");
  append(L"}\n");
                                                            #line 2035 "PrintCLike.cpp.template"
                                                                  }
                                                                  openMethod(stringType(), sharedNames ? L"" : L"static ", L"getTerminalName", L"int id");
                                                                  print(leftBrace());
                                                            #line 2965 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return TOKEN[id];");
                                                            #line 2039 "PrintCLike.cpp.template"
                                                                  print(rightBrace());
                                                            #line 2970 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 2041 "PrintCLike.cpp.template"
                                                                  openMethod(stringType(), sharedNames ? L"" : L"static ", L"getNonterminalName", L"int id");
                                                                  print(leftBrace());
                                                            #line 2975 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return ");
                                                            #line 2044 "PrintCLike.cpp.template"
                                                                  printSyntheticNamePrefix();
                                                            #line 2980 "PrintCLike.cpp"
  append(L"NONTERMINAL[id]");
                                                            #line 2045 "PrintCLike.cpp.template"
                                                                  printSyntheticNameSuffix();
                                                            #line 2984 "PrintCLike.cpp"
  append(L";");
                                                            #line 2046 "PrintCLike.cpp.template"
                                                                  print(rightBrace());
                                                            #line 2988 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 2048 "PrintCLike.cpp.template"
                                                                }
                                                              }

                                                              if (isJavascript() || isTypescript() || isHaxe())
                                                              {
                                                                openMethod(L"", L"static ", L"getExpectedTokenCodes", L"ParseException e");
                                                                print(leftBrace());
                                                            #line 2998 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var expected");
                                                            #line 2056 "PrintCLike.cpp.template"
                                                                if (isTypescript())
                                                                {
                                                            #line 3004 "PrintCLike.cpp"
  append(L": number[]");
                                                            #line 2058 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3008 "PrintCLike.cpp"
  append(L";\n");
  append(L"  if (e.getExpected() < 0)\n");
  append(L"  {\n");
  append(L"    expected = ");
                                                            #line 2062 "PrintCLike.cpp.template"
                                                                print(staticPrefix());
                                                            #line 3015 "PrintCLike.cpp"
  append(L"getTokenSetCodes(- e.getState());\n");
  append(L"  }\n");
  append(L"  else\n");
  append(L"  {\n");
  append(L"    expected = [e.getExpected()];\n");
  append(L"  }\n");
  append(L"  return expected;\n");
  append(L"}");
                                                            #line 2070 "PrintCLike.cpp.template"
                                                                if (! isTypescript())
                                                                {
                                                            #line 3027 "PrintCLike.cpp"
  append(L";");
                                                            #line 2072 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3031 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 2074 "PrintCLike.cpp.template"
                                                                openMethod(L"", L"static ", L"getExpectedTokenSet", L"ParseException e");
                                                                print(leftBrace());
                                                            #line 3036 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var expected");
                                                            #line 2077 "PrintCLike.cpp.template"
                                                                if (isTypescript())
                                                                {
                                                            #line 3042 "PrintCLike.cpp"
  append(L": string[]");
                                                            #line 2079 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3046 "PrintCLike.cpp"
  append(L";\n");
  append(L"  if (e.getExpected() < 0)\n");
  append(L"  {\n");
  append(L"    expected = ");
                                                            #line 2083 "PrintCLike.cpp.template"
                                                                print(staticPrefix());
                                                            #line 3053 "PrintCLike.cpp"
  append(L"getTokenSet(- e.getState());\n");
  append(L"  }\n");
  append(L"  else\n");
  append(L"  {\n");
  append(L"    expected = [");
                                                            #line 2088 "PrintCLike.cpp.template"
                                                                print(staticPrefix());
                                                                print(tokenTableName());
                                                            #line 3062 "PrintCLike.cpp"
  append(L"[e.getExpected()]];\n");
  append(L"  }\n");
  append(L"  return expected;\n");
  append(L"}");
                                                            #line 2093 "PrintCLike.cpp.template"
                                                                if (! isTypescript())
                                                                {
                                                            #line 3070 "PrintCLike.cpp"
  append(L";");
                                                            #line 2095 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3074 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 2097 "PrintCLike.cpp.template"
                                                                if (isHaxe())
                                                                {
                                                            #line 3079 "PrintCLike.cpp"
  append(L"\n");
  append(L"public function getErrorMessage(e: ParseException): String");
                                                            #line 2100 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                                  openMethod(stringType(), L"static ", L"getErrorMessage", L"ParseException e");
                                                                }
                                                                print(leftBrace());
                                                            #line 3089 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var message = e.getMessage();");
                                                            #line 2107 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                                  increaseIndent();
                                                            #line 3096 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 2111 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                            #line 3101 "PrintCLike.cpp"
  append(L"e.isAmbiguousInput()");
                                                            #line 2112 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  print(leftBrace());
                                                            #line 3106 "PrintCLike.cpp"
  append(L"\n");
  append(L"  message += \"\\n\"");
                                                            #line 2115 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 3111 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 2117 "PrintCLike.cpp.template"
                                                                  print(elseWithBraces());
                                                                }
                                                            #line 3116 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var found = ");
                                                            #line 2120 "PrintCLike.cpp.template"
                                                                if (! isHaxe())
                                                                {
                                                                  print(L"this.");
                                                                }
                                                            #line 3124 "PrintCLike.cpp"
  append(L"getOffendingToken(e);\n");
  append(L"  var tokenSet = ");
                                                            #line 2125 "PrintCLike.cpp.template"
                                                                if (isHaxe())
                                                                {
                                                                  print(L"getExpectedTokenCodes(e).map(function(code) return TOKEN[code]);");
                                                                }
                                                                else
                                                                {
                                                                  print(L"this.getExpectedTokenSet(e);");
                                                                }
                                                            #line 3136 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var size = e.getEnd() - e.getBegin();\n");
  append(L"  message += (found == null ? \"\" : \", found \" + found)\n");
  append(L"          + \"\\nwhile expecting \"\n");
  append(L"          + (tokenSet.length == 1 ? tokenSet[0] : (\"[\" + tokenSet.join(\", \") + \"]\"))\n");
  append(L"          + \"\\n\"\n");
  append(L"          + (size == 0 || found != null ? \"\" : \"after successfully scanning \" + size + \" characters beginning \");");
                                                            #line 2140 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                                  decreaseIndent();
                                                            #line 3148 "PrintCLike.cpp"
  append(L"\n");
  append(L"  }");
                                                            #line 2144 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3153 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var prefix = ");
                                                            #line 2146 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 3158 "PrintCLike.cpp"
  append(L"input.");
                                                            #line 2147 "PrintCLike.cpp.template"
                                                                if (isHaxe())
                                                                {
                                                            #line 3163 "PrintCLike.cpp"
  append(L"getS");
                                                            #line 2149 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 3169 "PrintCLike.cpp"
  append(L"subs");
                                                            #line 2152 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3173 "PrintCLike.cpp"
  append(L"tring(0, e.getBegin());\n");
  append(L"  var lines = prefix.split(\"\\n\");\n");
  append(L"  var line = lines.length;\n");
  append(L"  var column = lines[line - 1].length + 1;\n");
  append(L"  return message\n");
  append(L"       + \"at line \" + line + \", column \" + column + \":\\n...\"\n");
  append(L"       + ");
                                                            #line 2159 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                                if (isHaxe())
                                                                {
                                                            #line 3185 "PrintCLike.cpp"
  append(L"input.getString(e.getBegin(), input.length < e.getBegin() + 64 ? input.length - e.getBegin() : 64");
                                                            #line 2163 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 3191 "PrintCLike.cpp"
  append(L"input.substring(e.getBegin(), Math.min(");
                                                            #line 2166 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 3195 "PrintCLike.cpp"
  append(L"input.length, e.getBegin() + 64)");
                                                            #line 2168 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3199 "PrintCLike.cpp"
  append(L")\n");
  append(L"       + \"...\";\n");
  append(L"}");
                                                            #line 2171 "PrintCLike.cpp.template"
                                                                if (! isTypescript())
                                                                {
                                                            #line 3206 "PrintCLike.cpp"
  append(L";");
                                                            #line 2173 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3210 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 2175 "PrintCLike.cpp.template"
                                                              }
                                                              else if (isJava())
                                                              {
                                                                openMethod(L"int[] ", L"static ", L"getExpectedTokenCodes", L"ParseException e");
                                                                print(leftBrace());
                                                            #line 3218 "PrintCLike.cpp"
  append(L"\n");
  append(L"  int[] expected");
                                                            #line 2181 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                            #line 3224 "PrintCLike.cpp"
  append(L" = {}");
                                                            #line 2183 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3228 "PrintCLike.cpp"
  append(L";\n");
  append(L"  if (e.getExpected() >= 0)\n");
  append(L"  {\n");
  append(L"    expected = new int[]{e.getExpected()};\n");
  append(L"  }\n");
  append(L"  else");
                                                            #line 2189 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                            #line 3238 "PrintCLike.cpp"
  append(L" if (! e.isAmbiguousInput())");
                                                            #line 2191 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3242 "PrintCLike.cpp"
  append(L"\n");
  append(L"  {\n");
  append(L"    expected = getTokenSetCodes(- e.getState());\n");
  append(L"  }\n");
  append(L"  return expected;\n");
  append(L"}\n");
                                                            #line 2198 "PrintCLike.cpp.template"
                                                                openMethod(L"String[] ", L"static ", L"getExpectedTokenSet", L"ParseException e");
                                                                print(leftBrace());
                                                            #line 3252 "PrintCLike.cpp"
  append(L"\n");
  append(L"  String[] expected");
                                                            #line 2201 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                            #line 3258 "PrintCLike.cpp"
  append(L" = {}");
                                                            #line 2203 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3262 "PrintCLike.cpp"
  append(L";\n");
  append(L"  if (e.getExpected() >= 0)\n");
  append(L"  {\n");
  append(L"    expected = new String[]{TOKEN[e.getExpected()]};\n");
  append(L"  }\n");
  append(L"  else");
                                                            #line 2209 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                            #line 3272 "PrintCLike.cpp"
  append(L" if (! e.isAmbiguousInput())");
                                                            #line 2211 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3276 "PrintCLike.cpp"
  append(L"\n");
  append(L"  {\n");
  append(L"    expected = getTokenSet(- e.getState());\n");
  append(L"  }\n");
  append(L"  return expected;\n");
  append(L"}\n");
  append(L"\n");
  append(L"public String getErrorMessage(ParseException e)\n");
  append(L"{\n");
  append(L"  String message = e.getMessage();");
                                                            #line 2221 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                            #line 3290 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 2224 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                            #line 3295 "PrintCLike.cpp"
  append(L"e.isAmbiguousInput()");
                                                            #line 2225 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  printIndented(1, leftBrace());
                                                            #line 3300 "PrintCLike.cpp"
  append(L"\n");
  append(L"    message += \"\\n\"");
                                                            #line 2228 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 3305 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 2230 "PrintCLike.cpp.template"
                                                                  printIndented(1, elseWithBraces());
                                                                  increaseIndent();
                                                                }
                                                            #line 3312 "PrintCLike.cpp"
  append(L"\n");
  append(L"  String[] tokenSet = getExpectedTokenSet(e);\n");
  append(L"  String found = getOffendingToken(e);\n");
  append(L"  int size = e.getEnd() - e.getBegin();\n");
  append(L"  message += (found == null ? \"\" : \", found \" + found)\n");
  append(L"          + \"\\nwhile expecting \"\n");
  append(L"          + (tokenSet.length == 1 ? tokenSet[0] : java.util.Arrays.toString(tokenSet))\n");
  append(L"          + \"\\n\"\n");
  append(L"          + (size == 0 || found != null ? \"\" : \"after successfully scanning \" + size + \" characters beginning \");");
                                                            #line 2242 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                                  decreaseIndent();
                                                            #line 3326 "PrintCLike.cpp"
  append(L"\n");
  append(L"  }");
                                                            #line 2246 "PrintCLike.cpp.template"
                                                                }
                                                                if (codepoints)
                                                                {
                                                            #line 3333 "PrintCLike.cpp"
  append(L"\n");
  append(L"  String prefix = new String(input, 0, e.getBegin());\n");
  append(L"  int line = prefix.replaceAll(\"[");
  append(L"^");
  append(L"\\n]\", \"\").length() + 1;\n");
  append(L"  int column = prefix.codePointCount(prefix.lastIndexOf('\\n') + 1, prefix.length()) + 1;\n");
  append(L"  return message\n");
  append(L"       + \"at line \" + line + \", column \" + column + \":\\n...\"\n");
  append(L"       + new String(input, e.getBegin(), Math.min(input.length, e.getBegin() + 64) - e.getBegin())\n");
  append(L"       + \"...\";\n");
  append(L"}\n");
                                                            #line 2258 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 3349 "PrintCLike.cpp"
  append(L"\n");
  append(L"  String prefix = input.subSequence(0, e.getBegin()).toString();\n");
  append(L"  int line = prefix.replaceAll(\"[");
  append(L"^");
  append(L"\\n]\", \"\").length() + 1;\n");
  append(L"  int column = prefix.length() - prefix.lastIndexOf('\\n');\n");
  append(L"  return message\n");
  append(L"       + \"at line \" + line + \", column \" + column + \":\\n...\"\n");
  append(L"       + input.subSequence(e.getBegin(), Math.min(input.length(), e.getBegin() + 64))\n");
  append(L"       + \"...\";\n");
  append(L"}\n");
                                                            #line 2270 "PrintCLike.cpp.template"
                                                                }
                                                                if (! interfaceName.empty())
                                                                {
                                                            #line 3365 "PrintCLike.cpp"
  append(L"\n");
  append(L"public void parse()\n");
  append(L"{\n");
  append(L"  parse_");
                                                            #line 2276 "PrintCLike.cpp.template"
                                                                  print(Format::acceptableName<WString>(grammar->startSymbol()->name).c_str());
                                                            #line 3372 "PrintCLike.cpp"
  append(L"();\n");
  append(L"}\n");
                                                            #line 2279 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              else if (isCSharp())
                                                              {
                                                                openMethod(L"static int[] ", L"", L"getExpectedTokenCodes", L"ParseException e");
                                                                print(leftBrace());
                                                            #line 3382 "PrintCLike.cpp"
  append(L"\n");
  append(L"  int[] expected;\n");
  append(L"  if (e.getExpected() < 0)\n");
  append(L"  {\n");
  append(L"    expected = getTokenSetCodes(- e.getState());\n");
  append(L"  }\n");
  append(L"  else\n");
  append(L"  {\n");
  append(L"    expected = new int[]{e.getExpected()};\n");
  append(L"  }\n");
  append(L"  return expected;\n");
  append(L"}\n");
                                                            #line 2297 "PrintCLike.cpp.template"
                                                                openMethod(L"static String[] ", L"", L"getExpectedTokenSet", L"ParseException e");
                                                                print(leftBrace());
                                                            #line 3398 "PrintCLike.cpp"
  append(L"\n");
  append(L"  String[] expected;\n");
  append(L"  if (e.getExpected() < 0)\n");
  append(L"  {\n");
  append(L"    expected = getTokenSet(- e.getState());\n");
  append(L"  }\n");
  append(L"  else\n");
  append(L"  {\n");
  append(L"    expected = new String[]{TOKEN[e.getExpected()]};\n");
  append(L"  }\n");
  append(L"  return expected;\n");
  append(L"}\n");
  append(L"\n");
  append(L"public String getErrorMessage(ParseException e)\n");
  append(L"{\n");
  append(L"  String message = e.getMessage();");
                                                            #line 2314 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                            #line 3418 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if (e.isAmbiguousInput())\n");
  append(L"  {\n");
  append(L"    message += \"\\n\";\n");
  append(L"  }\n");
  append(L"  else\n");
  append(L"  {");
                                                            #line 2322 "PrintCLike.cpp.template"
                                                                  increaseIndent();
                                                                }
                                                            #line 3429 "PrintCLike.cpp"
  append(L"\n");
  append(L"  String[] tokenSet = System.Array.ConvertAll(getExpectedTokenCodes(e), code => TOKEN[code]);\n");
  append(L"  String found = getOffendingToken(e);\n");
  append(L"  int size = e.getEnd() - e.getBegin();\n");
  append(L"  message += (found == null ? \"\" : \", found \" + found)\n");
  append(L"          + \"\\nwhile expecting \"\n");
  append(L"          + (tokenSet.Length == 1 ? tokenSet[0] : (\"[\" + String.Join(\", \", tokenSet) + \"]\"))\n");
  append(L"          + \"\\n\"\n");
  append(L"          + (size == 0 || found != null ? \"\" : \"after successfully scanning \" + size + \" characters beginning \");");
                                                            #line 2333 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                                  decreaseIndent();
                                                            #line 3443 "PrintCLike.cpp"
  append(L"\n");
  append(L"  }");
                                                            #line 2337 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3448 "PrintCLike.cpp"
  append(L"\n");
  append(L"  String prefix = input.Substring(0, e.getBegin());\n");
  append(L"  int line = prefix.Length - prefix.Replace(\"\\n\", \"\").Length + 1;\n");
  append(L"  int column = prefix.Length - prefix.LastIndexOf('\\n');\n");
  append(L"  return message\n");
  append(L"       + \"at line \" + line + \", column \" + column + \":\\n...\"\n");
  append(L"       + input.Substring(e.getBegin(), Math.Min(input.Length, e.getBegin() + 64) - e.getBegin())\n");
  append(L"       + \"...\";\n");
  append(L"}\n");
                                                            #line 2347 "PrintCLike.cpp.template"
                                                                if (! interfaceName.empty())
                                                                {
                                                            #line 3461 "PrintCLike.cpp"
  append(L"\n");
  append(L"public void parse()\n");
  append(L"{\n");
  append(L"  parse_");
                                                            #line 2352 "PrintCLike.cpp.template"
                                                                  print(Format::acceptableName<WString>(grammar->startSymbol()->name).c_str());
                                                            #line 3468 "PrintCLike.cpp"
  append(L"();\n");
  append(L"}\n");
                                                            #line 2355 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              else if (isGo())
                                                              {
                                                            #line 3476 "PrintCLike.cpp"
  append(L"\n");
  append(L"func GetExpectedTokenCodes(e ParseError) []int {\n");
  append(L"  if e.expected < 0 {\n");
  append(L"    return ");
                                                            #line 2362 "PrintCLike.cpp.template"
                                                                print(noLexer ? L"GetTokenSetCodes" : L"getTokenSetCodes");
                                                            #line 3483 "PrintCLike.cpp"
  append(L"(- e.state)\n");
  append(L"  } else {\n");
  append(L"    return []int {e.expected}\n");
  append(L"  }\n");
  append(L"}\n");
  append(L"\n");
  append(L"func GetExpectedTokenSet(e ParseError) []string {\n");
  append(L"  if e.expected < 0 {\n");
  append(L"    return ");
                                                            #line 2371 "PrintCLike.cpp.template"
                                                                print(noLexer ? L"GetTokenSet" : L"getTokenSet");
                                                            #line 3495 "PrintCLike.cpp"
  append(L"(- e.state)\n");
  append(L"  } else {\n");
  append(L"    singleton := [...]string {");
                                                            #line 2374 "PrintCLike.cpp.template"
                                                                print(tokenTableName());
                                                            #line 3501 "PrintCLike.cpp"
  append(L"[e.expected]}\n");
  append(L"    return singleton[:]\n");
  append(L"  }\n");
  append(L"}\n");
  append(L"\n");
  append(L"func (this *");
                                                            #line 2380 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 3510 "PrintCLike.cpp"
  append(L") GetErrorMessage(e ParseError) string {\n");
  append(L"  message := e.Error()");
                                                            #line 2382 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                            #line 3516 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if e.IsAmbiguousInput() {\n");
  append(L"    message += \"\\n\"\n");
  append(L"  } else {");
                                                            #line 2387 "PrintCLike.cpp.template"
                                                                  increaseIndent();
                                                                }
                                                            #line 3524 "PrintCLike.cpp"
  append(L"\n");
  append(L"  found := GetOffendingToken(e)\n");
  append(L"  if found != \"\" {\n");
  append(L"    message += \", found \"\n");
  append(L"    message += found\n");
  append(L"  }\n");
  append(L"  expected := GetExpectedTokenSet(e)\n");
  append(L"  message += \"\\nwhile expecting \"\n");
  append(L"  delimiter := \"\"\n");
  append(L"  if len(expected) != 1 {\n");
  append(L"    delimiter = \"[\"\n");
  append(L"  }\n");
  append(L"  for _, token := range expected {\n");
  append(L"    message += delimiter\n");
  append(L"    message += token\n");
  append(L"    delimiter = \", \"\n");
  append(L"  }\n");
  append(L"  if len(expected) != 1 {\n");
  append(L"    message += \"]\"\n");
  append(L"  }\n");
  append(L"  message += \"\\n\"\n");
  append(L"  size := e.GetEnd() - e.GetBegin()\n");
  append(L"  if size != 0 && found == \"\" {\n");
  append(L"    message += \"after successfully scanning \"\n");
  append(L"    message += strconv.Itoa(size)\n");
  append(L"    message += \" characters beginning \"\n");
  append(L"  }");
                                                            #line 2415 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                                  decreaseIndent();
                                                            #line 3556 "PrintCLike.cpp"
  append(L"\n");
  append(L"  }");
                                                            #line 2419 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3561 "PrintCLike.cpp"
  append(L"\n");
  append(L"  line := 1\n");
  append(L"  column := 1\n");
  append(L"  for i := 0; i < e.GetBegin(); i++ {\n");
  append(L"    if this.input[i] == '\\n' {\n");
  append(L"      line++\n");
  append(L"      column = 1\n");
  append(L"    } else {\n");
  append(L"      column++\n");
  append(L"    }\n");
  append(L"  }\n");
  append(L"  message += \"at line \"\n");
  append(L"  message += strconv.Itoa(line)\n");
  append(L"  message += \", column \"\n");
  append(L"  message += strconv.Itoa(column)\n");
  append(L"  message += \":\\n...\"\n");
  append(L"  end := e.GetBegin() + 64\n");
  append(L"  if end > len(this.input) {\n");
  append(L"    end = len(this.input)\n");
  append(L"  }\n");
  append(L"  message += this.input[e.GetBegin() : end]\n");
  append(L"  message += \"...\"\n");
  append(L"  return message\n");
  append(L"}\n");
                                                            #line 2444 "PrintCLike.cpp.template"
                                                                if (! interfaceName.empty())
                                                                {
                                                            #line 3589 "PrintCLike.cpp"
  append(L"\n");
  append(L"public void parse()\n");
  append(L"{\n");
  append(L"  parse_");
                                                            #line 2449 "PrintCLike.cpp.template"
                                                                  print(Format::acceptableName<WString>(grammar->startSymbol()->name).c_str());
                                                            #line 3596 "PrintCLike.cpp"
  append(L"();\n");
  append(L"}\n");
                                                            #line 2452 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              else if (isPython())
                                                              {
                                                            #line 3604 "PrintCLike.cpp"
  append(L"\n");
  append(L"@staticmethod\n");
  append(L"def getExpectedTokenCodes(e):\n");
  append(L"  if e.expected < 0:\n");
  append(L"    return ");
                                                            #line 2460 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 3612 "PrintCLike.cpp"
  append(L".getTokenSetCodes(- e.state)\n");
  append(L"  else:\n");
  append(L"    return [e.expected]\n");
  append(L"\n");
  append(L"@staticmethod\n");
  append(L"def getExpectedTokenSet(e):\n");
  append(L"  if e.expected < 0:\n");
  append(L"    return ");
                                                            #line 2468 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 3623 "PrintCLike.cpp"
  append(L".getTokenSet(- e.state)\n");
  append(L"  else:\n");
  append(L"    return [");
                                                            #line 2471 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 3629 "PrintCLike.cpp"
  append(L".TOKEN[e.expected]]\n");
  append(L"\n");
  append(L"def getErrorMessage(self, e):\n");
  append(L"  message = e.error()");
                                                            #line 2475 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                            #line 3637 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if e.isAmbiguousInput():\n");
  append(L"    message += \"\\n\"\n");
  append(L"  else:");
                                                            #line 2480 "PrintCLike.cpp.template"
                                                                  increaseIndent();
                                                                }
                                                            #line 3645 "PrintCLike.cpp"
  append(L"\n");
  append(L"  found = ");
                                                            #line 2483 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 3650 "PrintCLike.cpp"
  append(L".getOffendingToken(e)\n");
  append(L"  if found != \"\":\n");
  append(L"    message += \", found \"\n");
  append(L"    message += found\n");
  append(L"  expected = ");
                                                            #line 2488 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 3658 "PrintCLike.cpp"
  append(L".getExpectedTokenSet(e)\n");
  append(L"  message += \"\\nwhile expecting \"\n");
  append(L"  delimiter = \"\"\n");
  append(L"  if len(expected) != 1:\n");
  append(L"    delimiter = \"[\"\n");
  append(L"  for token in expected:\n");
  append(L"    message += delimiter\n");
  append(L"    message += token\n");
  append(L"    delimiter = \", \"\n");
  append(L"  if len(expected) != 1:\n");
  append(L"    message += \"]\"\n");
  append(L"  message += \"\\n\"\n");
  append(L"  size = e.getEnd() - e.getBegin()\n");
  append(L"  if size != 0 and found == \"\":\n");
  append(L"    message += \"after successfully scanning \"\n");
  append(L"    message += str(size)\n");
  append(L"    message += \" characters beginning \" ");
                                                            #line 2505 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                                  decreaseIndent();
                                                                }
                                                            #line 3681 "PrintCLike.cpp"
  append(L"\n");
  append(L"  line = 1\n");
  append(L"  column = 1\n");
  append(L"  for i in range(e.getBegin()):\n");
  append(L"    if self.input[i] == '\\n':\n");
  append(L"      line += 1\n");
  append(L"      column = 1\n");
  append(L"    else:\n");
  append(L"      column += 1\n");
  append(L"  message += \"at line \"\n");
  append(L"  message += str(line)\n");
  append(L"  message += \", column \"\n");
  append(L"  message += str(column)\n");
  append(L"  message += \":\\n...\"\n");
  append(L"  end = e.getBegin() + 64\n");
  append(L"  if end > len(self.input):\n");
  append(L"    end = len(self.input)\n");
  append(L"  message += self.input[e.getBegin() : end]\n");
  append(L"  message += \"...\"\n");
  append(L"  return message\n");
                                                            #line 2529 "PrintCLike.cpp.template"
                                                                if (! interfaceName.empty())
                                                                {
                                                            #line 3705 "PrintCLike.cpp"
  append(L"\n");
  append(L"public void parse()\n");
  append(L"{\n");
  append(L"  parse_");
                                                            #line 2534 "PrintCLike.cpp.template"
                                                                  print(Format::acceptableName<WString>(grammar->startSymbol()->name).c_str());
                                                            #line 3712 "PrintCLike.cpp"
  append(L"();\n");
  append(L"}\n");
                                                            #line 2537 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                              else if (isScala())
                                                              {
                                                              }
                                                              else
                                                              {
                                                                openMethod(L"static void ", L"", L"getExpectedTokenCodes", L"const ParseException &e, int *set, int size");
                                                                print(leftBrace());
                                                            #line 3725 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if (e.expected < 0)\n");
  append(L"  {\n");
  append(L"    getTokenSetCodes(- e.state, set, size);\n");
  append(L"  }\n");
  append(L"  else if (size == 1)\n");
  append(L"  {\n");
  append(L"    set[0] = -1;\n");
  append(L"  }\n");
  append(L"  else if (size > 1)\n");
  append(L"  {\n");
  append(L"    set[0] = e.expected;\n");
  append(L"    set[1] = -1;\n");
  append(L"  }\n");
  append(L"}\n");
                                                            #line 2561 "PrintCLike.cpp.template"
                                                                WString args(L"const ParseException &e, ");
                                                                                                                 args += stringType();
                                                                                                                 args += L"*set, int size";
                                                                                                                 openMethod(L"static void ", L"", L"getExpectedTokenSet", args.c_str());
                                                                                                                 print(leftBrace());
                                                            #line 3747 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if (e.expected < 0)\n");
  append(L"  {\n");
  append(L"    getTokenSet(- e.state, set, size);\n");
  append(L"  }\n");
  append(L"  else if (size == 1)\n");
  append(L"  {\n");
  append(L"    set[0] = 0;\n");
  append(L"  }\n");
  append(L"  else if (size > 1)\n");
  append(L"  {\n");
  append(L"    set[0] = ");
                                                            #line 2577 "PrintCLike.cpp.template"
                                                                print(tokenTableName());
                                                            #line 3762 "PrintCLike.cpp"
  append(L"[e.expected];\n");
  append(L"    set[1] = 0;\n");
  append(L"  }\n");
  append(L"}\n");
  append(L"\n");
  append(L"static std::");
                                                            #line 2583 "PrintCLike.cpp.template"
                                                                if (stringIntroducer()[0]) append(L"w");
                                                            #line 3771 "PrintCLike.cpp"
  append(L"string to_");
                                                            #line 2584 "PrintCLike.cpp.template"
                                                                if (stringIntroducer()[0]) append(L"w");
                                                            #line 3775 "PrintCLike.cpp"
  append(L"string(int i)\n");
  append(L"{\n");
  append(L"  const ");
                                                            #line 2587 "PrintCLike.cpp.template"
                                                                if (stringIntroducer()[0]) append(L"w");
                                                            #line 3781 "PrintCLike.cpp"
  append(L"char");
                                                            #line 2588 "PrintCLike.cpp.template"
                                                                if (stringIntroducer()[0]) append(L"_t");
                                                            #line 3785 "PrintCLike.cpp"
  append(L" *sign = i < 0 ? ");
                                                            #line 2589 "PrintCLike.cpp.template"
                                                                append(stringIntroducer());
                                                            #line 3789 "PrintCLike.cpp"
  append(L"\"-\" : ");
                                                            #line 2590 "PrintCLike.cpp.template"
                                                                append(stringIntroducer());
                                                            #line 3793 "PrintCLike.cpp"
  append(L"\"\";\n");
  append(L"  std::");
                                                            #line 2592 "PrintCLike.cpp.template"
                                                                if (stringIntroducer()[0]) append(L"w");
                                                            #line 3798 "PrintCLike.cpp"
  append(L"string a;\n");
  append(L"  do\n");
  append(L"  {\n");
  append(L"    a += ");
                                                            #line 2596 "PrintCLike.cpp.template"
                                                                append(stringIntroducer());
                                                            #line 3805 "PrintCLike.cpp"
  append(L"'0' + abs(i % 10);\n");
  append(L"    i /= 10;\n");
  append(L"  }\n");
  append(L"  while (i != 0);\n");
  append(L"  a += sign;\n");
  append(L"  std::reverse(a.begin(), a.end());\n");
  append(L"  return a;\n");
  append(L"}\n");
  append(L"\n");
  append(L"std::");
                                                            #line 2606 "PrintCLike.cpp.template"
                                                                if (stringIntroducer()[0]) append(L"w");
                                                            #line 3818 "PrintCLike.cpp"
  append(L"string getErrorMessage(const ParseException &e)\n");
  append(L"{\n");
  append(L"  std::");
                                                            #line 2609 "PrintCLike.cpp.template"
                                                                if (stringIntroducer()[0]) append(L"w");
                                                            #line 3824 "PrintCLike.cpp"
  append(L"string message(e.getMessage());");
                                                            #line 2610 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                            #line 3829 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if (e.isAmbiguousInput())\n");
  append(L"  {\n");
  append(L"    message += ");
                                                            #line 2615 "PrintCLike.cpp.template"
                                                                  print(stringIntroducer());
                                                            #line 3836 "PrintCLike.cpp"
  append(L"\"\\n\";\n");
  append(L"  }\n");
  append(L"  else\n");
  append(L"  {");
                                                            #line 2619 "PrintCLike.cpp.template"
                                                                  increaseIndent();
                                                                }
                                                            #line 3844 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 2622 "PrintCLike.cpp.template"
                                                                print(stringType());
                                                            #line 3849 "PrintCLike.cpp"
  append(L"found = getOffendingToken(e);\n");
  append(L"  if (found != 0)\n");
  append(L"  {\n");
  append(L"    message += ");
                                                            #line 2626 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3856 "PrintCLike.cpp"
  append(L"\", found \";\n");
  append(L"    message += found;\n");
  append(L"  }\n");
  append(L"  ");
                                                            #line 2630 "PrintCLike.cpp.template"
                                                                print(stringType());
                                                            #line 3863 "PrintCLike.cpp"
  append(L"expected[64];\n");
  append(L"  getExpectedTokenSet(e, expected, sizeof expected / sizeof *expected);\n");
  append(L"  message += ");
                                                            #line 2633 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3869 "PrintCLike.cpp"
  append(L"\"\\nwhile expecting \";\n");
  append(L"  ");
                                                            #line 2635 "PrintCLike.cpp.template"
                                                                print(stringType());
                                                            #line 3874 "PrintCLike.cpp"
  append(L"delimiter(expected[1] ? ");
                                                            #line 2636 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3878 "PrintCLike.cpp"
  append(L"\"[\" : ");
                                                            #line 2637 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3882 "PrintCLike.cpp"
  append(L"\"\");\n");
  append(L"  for (");
                                                            #line 2639 "PrintCLike.cpp.template"
                                                                print(stringType());
                                                            #line 3887 "PrintCLike.cpp"
  append(L"*x = expected; *x; ++x)\n");
  append(L"  {\n");
  append(L"    message += delimiter;\n");
  append(L"    message += *x;\n");
  append(L"    delimiter = ");
                                                            #line 2644 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3895 "PrintCLike.cpp"
  append(L"\", \";\n");
  append(L"  }\n");
  append(L"  message += expected[1] ? ");
                                                            #line 2647 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3901 "PrintCLike.cpp"
  append(L"\"]\\n\" : ");
                                                            #line 2648 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3905 "PrintCLike.cpp"
  append(L"\"\\n\";\n");
  append(L"  int size = e.getEnd() - e.getBegin();\n");
  append(L"  if (size != 0 && found == 0)\n");
  append(L"  {\n");
  append(L"    message += ");
                                                            #line 2653 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3913 "PrintCLike.cpp"
  append(L"\"after successfully scanning \";\n");
  append(L"    message += to_");
                                                            #line 2655 "PrintCLike.cpp.template"
                                                                if (stringIntroducer()[0]) append(L"w");
                                                            #line 3918 "PrintCLike.cpp"
  append(L"string(size);\n");
  append(L"    message += ");
                                                            #line 2657 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3923 "PrintCLike.cpp"
  append(L"\" characters beginning \";\n");
  append(L"  }");
                                                            #line 2659 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                                  decreaseIndent();
                                                            #line 3930 "PrintCLike.cpp"
  append(L"\n");
  append(L"  }");
                                                            #line 2663 "PrintCLike.cpp.template"
                                                                }
                                                            #line 3935 "PrintCLike.cpp"
  append(L"\n");
  append(L"  int line = 1;\n");
  append(L"  int column = 1;\n");
  append(L"  for (int i = 0; i < e.getBegin(); ++i)\n");
  append(L"  {\n");
  append(L"    if (input[i] == L'\\n')\n");
  append(L"    {\n");
  append(L"      ++line;\n");
  append(L"      column = 1;\n");
  append(L"    }\n");
  append(L"    else\n");
  append(L"    {\n");
  append(L"      ++column;\n");
  append(L"    }\n");
  append(L"  }\n");
  append(L"  message += ");
                                                            #line 2679 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3954 "PrintCLike.cpp"
  append(L"\"at line \";\n");
  append(L"  message += to_");
                                                            #line 2681 "PrintCLike.cpp.template"
                                                                if (stringIntroducer()[0]) append(L"w");
                                                            #line 3959 "PrintCLike.cpp"
  append(L"string(line);\n");
  append(L"  message += ");
                                                            #line 2683 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3964 "PrintCLike.cpp"
  append(L"\", column \";\n");
  append(L"  message += to_");
                                                            #line 2685 "PrintCLike.cpp.template"
                                                                if (stringIntroducer()[0]) append(L"w");
                                                            #line 3969 "PrintCLike.cpp"
  append(L"string(column);\n");
  append(L"  message += ");
                                                            #line 2687 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3974 "PrintCLike.cpp"
  append(L"\":\\n...\";\n");
  append(L"  ");
                                                            #line 2689 "PrintCLike.cpp.template"
                                                                print(stringType());
                                                            #line 3979 "PrintCLike.cpp"
  append(L"w = input + e.getBegin();\n");
  append(L"  for (int i = 0; i < 64 && *w; ++i)\n");
  append(L"  {\n");
  append(L"    message += *w++;\n");
  append(L"  }\n");
  append(L"  message += ");
                                                            #line 2695 "PrintCLike.cpp.template"
                                                                print(stringIntroducer());
                                                            #line 3988 "PrintCLike.cpp"
  append(L"\"...\";\n");
  append(L"  return message;\n");
  append(L"}\n");
                                                            #line 2699 "PrintCLike.cpp.template"
                                                              }
                                                              if (! isGo())
                                                                decreaseIndent();
                                                            }

                                                            void PrintCLike::printEpilog()
                                                            {
                                                              Trace("PrintCLike::printEpilog");

                                                              if (trace && ! isLrParser)
                                                              {
                                                                increaseIndent();
                                                                WString type(stringType());
                                                                if (type.size() == 0) type = L"String ";
                                                                WString args(type);
                                                                args += L"method, ";
                                                                args += type;
                                                                args += L"occasion, ";
                                                                args += type;
                                                                args += L"name";
                                                                openMethod(voidType(), L"", L"traceNonterminal", args.c_str());
                                                                print(leftBrace());
                                                                if (isCpp())
                                                                {
                                                            #line 4017 "PrintCLike.cpp"
  append(L"\n");
  append(L"  fprintf(stderr, \"  <%s %snonterminal=\\\"%s\\\"\", ");
                                                            #line 2724 "PrintCLike.cpp.template"
                                                                  if (stringIntroducer()[0])
                                                                  {
                                                            #line 4023 "PrintCLike.cpp"
  append(L"Utf8Encoder::encode(");
                                                            #line 2726 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 4027 "PrintCLike.cpp"
  append(L"method");
                                                            #line 2727 "PrintCLike.cpp.template"
                                                                  if (stringIntroducer()[0])
                                                                  {
                                                            #line 4032 "PrintCLike.cpp"
  append(L").c_str()");
                                                            #line 2729 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 4036 "PrintCLike.cpp"
  append(L", ");
                                                            #line 2730 "PrintCLike.cpp.template"
                                                                  if (stringIntroducer()[0])
                                                                  {
                                                            #line 4041 "PrintCLike.cpp"
  append(L"Utf8Encoder::encode(");
                                                            #line 2732 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 4045 "PrintCLike.cpp"
  append(L"occasion");
                                                            #line 2733 "PrintCLike.cpp.template"
                                                                  if (stringIntroducer()[0])
                                                                  {
                                                            #line 4050 "PrintCLike.cpp"
  append(L").c_str()");
                                                            #line 2735 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 4054 "PrintCLike.cpp"
  append(L", ");
                                                            #line 2736 "PrintCLike.cpp.template"
                                                                  if (stringIntroducer()[0])
                                                                  {
                                                            #line 4059 "PrintCLike.cpp"
  append(L"Utf8Encoder::encode(");
                                                            #line 2738 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 4063 "PrintCLike.cpp"
  append(L"name");
                                                            #line 2739 "PrintCLike.cpp.template"
                                                                  if (stringIntroducer()[0])
                                                                  {
                                                            #line 4068 "PrintCLike.cpp"
  append(L").c_str()");
                                                            #line 2741 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 4072 "PrintCLike.cpp"
  append(L");\n");
  append(L"  if (l1 != 0)\n");
  append(L"    fprintf(stderr, \" input=\\\"%s\\\"\", ");
                                                            #line 2744 "PrintCLike.cpp.template"
                                                                  if (stringIntroducer()[0])
                                                                  {
                                                            #line 4079 "PrintCLike.cpp"
  append(L"Utf8Encoder::encode(");
                                                            #line 2746 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 4083 "PrintCLike.cpp"
  append(L"xmlEscape(lookaheadString().c_str(), 0).c_str()");
                                                            #line 2748 "PrintCLike.cpp.template"
                                                                  if (stringIntroducer()[0])
                                                                  {
                                                            #line 4088 "PrintCLike.cpp"
  append(L").c_str()");
                                                            #line 2750 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 4092 "PrintCLike.cpp"
  append(L");\n");
  append(L"  fprintf(stderr, \"/>\\n\");");
                                                            #line 2752 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                                  if (isHaxe())
                                                                  {
                                                            #line 4101 "PrintCLike.cpp"
  append(L"\n");
  append(L"  trace(");
                                                            #line 2758 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                                    if (isGo())
                                                                    {
                                                            #line 4110 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var inputAttr string\n");
  append(L"  if (this.l1 == 0) {\n");
  append(L"    inputAttr = \"\"\n");
  append(L"  } else {\n");
  append(L"    inputAttr = \" input=\\\"\" + xmlEscape(this.lookaheadString()) + \"\\\"\"\n");
  append(L"  }");
                                                            #line 2769 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 4120 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 2771 "PrintCLike.cpp.template"
                                                                    print(writeTrace());
                                                                  }
                                                            #line 4126 "PrintCLike.cpp"
  append(L"\"  <\" + method + \" \" + occasion + \"nonterminal=\\\"\" + name + \"\\\"\" + ");
                                                            #line 2774 "PrintCLike.cpp.template"
                                                                  if (isGo())
                                                                  {
                                                            #line 4131 "PrintCLike.cpp"
  append(L"inputAttr");
                                                            #line 2776 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 4137 "PrintCLike.cpp"
  append(L"(");
                                                            #line 2779 "PrintCLike.cpp.template"
                                                                    if (isScala())
                                                                    {
                                                            #line 4142 "PrintCLike.cpp"
  append(L"if (l1 == 0) \"\" else");
                                                            #line 2781 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (isPython())
                                                                    {
                                                            #line 4148 "PrintCLike.cpp"
  append(L"\"\" if self.l1 == 0 else");
                                                            #line 2784 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                                      print(thiz());
                                                            #line 4155 "PrintCLike.cpp"
  append(L"l1 == 0 ? \"\" :");
                                                            #line 2788 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 4159 "PrintCLike.cpp"
  append(L" \" input=\\\"\" + ");
                                                            #line 2789 "PrintCLike.cpp.template"
                                                                    print(staticPrefix());
                                                            #line 4163 "PrintCLike.cpp"
  append(L"xmlEscape(");
                                                            #line 2790 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 4167 "PrintCLike.cpp"
  append(L"lookaheadString");
                                                            #line 2791 "PrintCLike.cpp.template"
                                                                    if (! isScala()) print(L"()");
                                                            #line 4171 "PrintCLike.cpp"
  append(L") + \"\\\"\")");
                                                            #line 2792 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 4175 "PrintCLike.cpp"
  append(L" + \"/>");
                                                            #line 2793 "PrintCLike.cpp.template"
                                                                  if (isHaxe()) print(L"\")"); else print(L"\\n\"");
                                                                  print(endWriteTrace());
                                                                  print(semicolon());
                                                                }
                                                                print(rightBrace());
                                                            #line 4183 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 2799 "PrintCLike.cpp.template"
                                                                decreaseIndent();
                                                              }

                                                              if (grammar->automaticSemicolonInsertion)
                                                              {
                                                                if (! isGo())
                                                                  increaseIndent();
                                                                openMethod(boolType(), L"", L"followsLineTerminator", L"");
                                                                print(leftBrace());
                                                                increaseIndent();
                                                            #line 4196 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 2810 "PrintCLike.cpp.template"
                                                                print(intVar());
                                                            #line 4200 "PrintCLike.cpp"
  append(L"i");
                                                            #line 2811 "PrintCLike.cpp.template"
                                                                print(assign());
                                                                print(thiz());
                                                            #line 4205 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 2813 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 4209 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 2815 "PrintCLike.cpp.template"
                                                                print(ifLeftParen());
                                                                print(thiz());
                                                            #line 4215 "PrintCLike.cpp"
  append(L"e0 == ");
                                                            #line 2817 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 4219 "PrintCLike.cpp"
  append(L"b1");
                                                            #line 2818 "PrintCLike.cpp.template"
                                                                print(ifRightParen());
                                                                print(leftBrace());
                                                            #line 4224 "PrintCLike.cpp"
  append(L"\n");
  append(L"  i = ");
                                                            #line 2821 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 4229 "PrintCLike.cpp"
  append(L"b0");
                                                            #line 2822 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                print(rightBrace());
                                                                if (isScala() || isHaxe() || isPython())
                                                                {
                                                            #line 4236 "PrintCLike.cpp"
  append(L"\n");
  append(L"while ");
                                                            #line 2827 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 4243 "PrintCLike.cpp"
  append(L"\n");
  append(L"for ");
                                                            #line 2831 "PrintCLike.cpp.template"
                                                                }
                                                                print(ifLeftParen());
                                                                if (! (isScala() || isHaxe() || isPython()))
                                                                {
                                                            #line 4251 "PrintCLike.cpp"
  append(L"; ");
                                                            #line 2835 "PrintCLike.cpp.template"
                                                                }
                                                            #line 4255 "PrintCLike.cpp"
  append(L"i < ");
                                                            #line 2836 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 4259 "PrintCLike.cpp"
  append(L"b1");
                                                            #line 2837 "PrintCLike.cpp.template"
                                                                if (! (isScala() || isHaxe() || isPython()))
                                                                {
                                                            #line 4264 "PrintCLike.cpp"
  append(L"; i++");
                                                            #line 2839 "PrintCLike.cpp.template"
                                                                }
                                                                print(ifRightParen());
                                                                print(leftBrace());
                                                                increaseIndent();
                                                                if (isGo())
                                                                {
                                                            #line 4273 "PrintCLike.cpp"
  append(L"\n");
  append(L"c, _ := utf8.DecodeRuneInString(this.input[i:])");
                                                            #line 2846 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 4280 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 2850 "PrintCLike.cpp.template"
                                                                  print(intVar());
                                                            #line 4284 "PrintCLike.cpp"
  append(L"c");
                                                            #line 2851 "PrintCLike.cpp.template"
                                                                  print(assign());
                                                                  if (isCpp() || isCSharp() || isPython() || (isJava() && codepoints))
                                                                  {
                                                                    if (isPython())
                                                                    {
                                                            #line 4292 "PrintCLike.cpp"
  append(L"ord(");
                                                            #line 2856 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(thiz());
                                                            #line 4297 "PrintCLike.cpp"
  append(L"input[i]");
                                                            #line 2858 "PrintCLike.cpp.template"
                                                                    if (isPython())
                                                                    {
                                                            #line 4302 "PrintCLike.cpp"
  append(L")");
                                                            #line 2860 "PrintCLike.cpp.template"
                                                                    }
                                                                  }
                                                                  else if (isHaxe())
                                                                  {
                                                            #line 4309 "PrintCLike.cpp"
  append(L"input.get(i)");
                                                            #line 2864 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                                    print(thiz());
                                                            #line 4316 "PrintCLike.cpp"
  append(L"input.char");
                                                            #line 2868 "PrintCLike.cpp.template"
                                                                    if (isTypescript() || isJavascript())
                                                                    {
                                                            #line 4321 "PrintCLike.cpp"
  append(L"Code");
                                                            #line 2870 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 4325 "PrintCLike.cpp"
  append(L"At(i)");
                                                            #line 2871 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(semicolon());
                                                                }
                                                            #line 4331 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 2875 "PrintCLike.cpp.template"
                                                                print(ifLeftParen());
                                                            #line 4336 "PrintCLike.cpp"
  append(L"c == 0xA ");
                                                            #line 2876 "PrintCLike.cpp.template"
                                                                if (isPython())
                                                                {
                                                            #line 4341 "PrintCLike.cpp"
  append(L"or");
                                                            #line 2878 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 4347 "PrintCLike.cpp"
  append(L"||");
                                                            #line 2881 "PrintCLike.cpp.template"
                                                                }
                                                            #line 4351 "PrintCLike.cpp"
  append(L" c == 0xD ");
                                                            #line 2882 "PrintCLike.cpp.template"
                                                                if (isPython())
                                                                {
                                                            #line 4356 "PrintCLike.cpp"
  append(L"or");
                                                            #line 2884 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 4362 "PrintCLike.cpp"
  append(L"||");
                                                            #line 2887 "PrintCLike.cpp.template"
                                                                }
                                                            #line 4366 "PrintCLike.cpp"
  append(L" c == 0x2028 ");
                                                            #line 2888 "PrintCLike.cpp.template"
                                                                if (isPython())
                                                                {
                                                            #line 4371 "PrintCLike.cpp"
  append(L"or");
                                                            #line 2890 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 4377 "PrintCLike.cpp"
  append(L"||");
                                                            #line 2893 "PrintCLike.cpp.template"
                                                                }
                                                            #line 4381 "PrintCLike.cpp"
  append(L" c == 0x2029");
                                                            #line 2894 "PrintCLike.cpp.template"
                                                                print(ifRightParen());
                                                                print(leftBrace());
                                                            #line 4386 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return ");
                                                            #line 2897 "PrintCLike.cpp.template"
                                                                if (isPython())
                                                                {
                                                            #line 4392 "PrintCLike.cpp"
  append(L"T");
                                                            #line 2899 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 4398 "PrintCLike.cpp"
  append(L"t");
                                                            #line 2902 "PrintCLike.cpp.template"
                                                                }
                                                            #line 4402 "PrintCLike.cpp"
  append(L"rue");
                                                            #line 2903 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                print(rightBrace());
                                                                if (isScala() || isPython())
                                                                {
                                                            #line 4409 "PrintCLike.cpp"
  append(L"\n");
  append(L"i += 1");
                                                            #line 2908 "PrintCLike.cpp.template"
                                                                }
                                                                else if (isHaxe())
                                                                {
                                                            #line 4416 "PrintCLike.cpp"
  append(L"\n");
  append(L"++i;");
                                                            #line 2912 "PrintCLike.cpp.template"
                                                                }

                                                                decreaseIndent();
                                                                print(rightBrace());
                                                            #line 4424 "PrintCLike.cpp"
  append(L"\n");
  append(L"return ");
                                                            #line 2917 "PrintCLike.cpp.template"
                                                                if (isPython())
                                                                {
                                                            #line 4430 "PrintCLike.cpp"
  append(L"F");
                                                            #line 2919 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 4436 "PrintCLike.cpp"
  append(L"f");
                                                            #line 2922 "PrintCLike.cpp.template"
                                                                }
                                                            #line 4440 "PrintCLike.cpp"
  append(L"alse");
                                                            #line 2923 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                decreaseIndent();
                                                                print(rightBrace());
                                                            #line 4446 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 2927 "PrintCLike.cpp.template"
                                                                if (! isGo())
                                                                  decreaseIndent();
                                                              }

                                                              if (isScala())
                                                              {
                                                            #line 4455 "PrintCLike.cpp"
  append(L"\n");
  append(L"  def getErrorMessage(e: ");
                                                            #line 2934 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 4460 "PrintCLike.cpp"
  append(L".ParseException) = {\n");
  append(L"    var message = e.getMessage");
                                                            #line 2936 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                            #line 4466 "PrintCLike.cpp"
  append(L"\n");
  append(L"    if (e.isAmbiguousInput)\n");
  append(L"      message += \"\\n\"\n");
  append(L"    else {");
                                                            #line 2941 "PrintCLike.cpp.template"
                                                                  increaseIndent();
                                                                }
                                                            #line 4474 "PrintCLike.cpp"
  append(L"\n");
  append(L"    val tokenSet = ");
                                                            #line 2944 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 4479 "PrintCLike.cpp"
  append(L".getExpectedTokenCodes(e).map(code => ");
                                                            #line 2945 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 4483 "PrintCLike.cpp"
  append(L".TOKEN(code))\n");
  append(L"    val found = ");
                                                            #line 2947 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 4488 "PrintCLike.cpp"
  append(L".getOffendingToken(e)\n");
  append(L"    val size = e.end - e.begin\n");
  append(L"    message += (if (found == null) \"\" else \", found \" + found) + \"\\nwhile expecting \" +\n");
  append(L"      (if (tokenSet.length == 1) tokenSet(0) else \"[\" + (tokenSet mkString \", \") + \"]\") + \"\\n\" +\n");
  append(L"      (if (size == 0 || found != null) \"\" else \"after successfully scanning \" + size + \" characters beginning \")");
                                                            #line 2953 "PrintCLike.cpp.template"
                                                                if (rejectsAmbiguity())
                                                                {
                                                            #line 4497 "PrintCLike.cpp"
  append(L"\n");
  append(L"    }");
                                                            #line 2956 "PrintCLike.cpp.template"
                                                                  decreaseIndent();
                                                                }
                                                            #line 4503 "PrintCLike.cpp"
  append(L"\n");
  append(L"    val prefix = input.substring(0, e.begin)\n");
  append(L"    val line = prefix.replaceAll(\"[");
  append(L"^");
  append(L"\\n]\", \"\").length + 1\n");
  append(L"    val column = prefix.length - prefix.lastIndexOf('\\n')\n");
  append(L"    message +\n");
  append(L"      \"at line \" + line + \", column \" + column + \":\\n...\" +\n");
  append(L"      input.substring(e.begin, math.min(input.length, e.begin + 64)) + \"...\"\n");
  append(L"  }\n");
                                                            #line 2966 "PrintCLike.cpp.template"
                                                              }

                                                              if (isLrParser)
                                                              {
                                                                if (! isGo())
                                                                  increaseIndent();
                                                                if (useGlr)
                                                                {
                                                                  if (isTypescript())
                                                                  {
                                                                    printGlrParseMethod();
                                                                    increaseIndent();
                                                                  }
                                                                  else if (isHaxe() || isScala())
                                                                  {
                                                                    printGlrParseMethod();
                                                                    decreaseIndent();
                                                                  }
                                                                  else
                                                                  {
                                                                    if (! isJavascript())
                                                                    {
                                                                      openStackNode();
                                                                      printCountMethod();
                                                                      closeStackNode();
                                                                    }
                                                                    openThread();
                                                                    increaseIndent();
                                                                  }
                                                                }
                                                                else
                                                                {
                                                                  WString pushArgs = L"int state, int lookback";
                                                                  pushArgs += tree ? L", int begin" : L"";
                                                                  openMethod(voidType(), L"", L"push", pushArgs.c_str());
                                                                  print(leftBrace());
                                                            #line 4551 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3003 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 4556 "PrintCLike.cpp"
  append(L"top += ");
                                                            #line 3004 "PrintCLike.cpp.template"
                                                                  if (tree)
                                                                  {
                                                            #line 4561 "PrintCLike.cpp"
  append(L"3");
                                                            #line 3006 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 4567 "PrintCLike.cpp"
  append(L"2");
                                                            #line 3009 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(semicolon());
                                                                  if (isJava())
                                                                  {
                                                            #line 4574 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if (top >= iStack.length)\n");
  append(L"  {\n");
  append(L"    iStack = Arrays.copyOf(iStack, iStack.length << 1);\n");
  append(L"  }");
                                                            #line 3017 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isCSharp())
                                                                  {
                                                            #line 4584 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if (top >= iStack.Length)\n");
  append(L"  {\n");
  append(L"    Array.Resize(ref iStack, iStack.Length << 1);\n");
  append(L"  }");
                                                            #line 3024 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isCpp())
                                                                  {
                                                            #line 4594 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if (top >= (int) iStack.size())\n");
  append(L"    iStack.resize(iStack.size() == 0 ? ");
                                                            #line 3029 "PrintCLike.cpp.template"
                                                                    print(tree ? L"192" : L"128");
                                                            #line 4600 "PrintCLike.cpp"
  append(L" : iStack.size() << 1);");
                                                            #line 3030 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isScala())
                                                                  {
                                                            #line 4606 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if (top >= iStack.size) {\n");
  append(L"    val newStack = new Array[Int](iStack.size << 1)\n");
  append(L"    Array.copy(iStack, 0, newStack, 0, iStack.size)\n");
  append(L"    iStack = newStack\n");
  append(L"  }");
                                                            #line 3038 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isGo())
                                                                  {
                                                            #line 4617 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if this.top >= len(this.iStack) {\n");
  append(L"    this.iStack = append(this.iStack, this.iStack...)\n");
  append(L"  }");
                                                            #line 3044 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isPython())
                                                                  {
                                                            #line 4626 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if self.top >= len(self.iStack):\n");
  append(L"    self.iStack.extend([0 for _ in range(len(self.iStack))])");
                                                            #line 3049 "PrintCLike.cpp.template"
                                                                  }
                                                                  if (tree)
                                                                  {
                                                            #line 4634 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3053 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 4639 "PrintCLike.cpp"
  append(L"iStack");
                                                            #line 3054 "PrintCLike.cpp.template"
                                                                    print(leftbracket());
                                                                    print(thiz());
                                                            #line 4644 "PrintCLike.cpp"
  append(L"top - 2");
                                                            #line 3056 "PrintCLike.cpp.template"
                                                                    print(rightbracket());
                                                            #line 4648 "PrintCLike.cpp"
  append(L" = begin");
                                                            #line 3057 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                            #line 4653 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3060 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 4658 "PrintCLike.cpp"
  append(L"iStack");
                                                            #line 3061 "PrintCLike.cpp.template"
                                                                  print(leftbracket());
                                                                  print(thiz());
                                                            #line 4663 "PrintCLike.cpp"
  append(L"top - 1");
                                                            #line 3063 "PrintCLike.cpp.template"
                                                                  print(rightbracket());
                                                            #line 4667 "PrintCLike.cpp"
  append(L" = state");
                                                            #line 3064 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 4671 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3066 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 4676 "PrintCLike.cpp"
  append(L"iStack");
                                                            #line 3067 "PrintCLike.cpp.template"
                                                                  print(leftbracket());
                                                                  print(thiz());
                                                            #line 4681 "PrintCLike.cpp"
  append(L"top");
                                                            #line 3069 "PrintCLike.cpp.template"
                                                                  print(rightbracket());
                                                            #line 4685 "PrintCLike.cpp"
  append(L" = lookback");
                                                            #line 3070 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  print(rightBrace());
                                                            #line 4690 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3073 "PrintCLike.cpp.template"
                                                                  printCountMethod();

                                                                  WString args(L"int target, int initialState");
                                                                  if (tree)
                                                                  {
                                                                    args += L", ";
                                                                    if (! isTypescript()) args += staticPrefix();
                                                                    args += L"BottomUpEventHandler";
                                                                    if (isTypescript()) args += L"|null";
                                                                    args += L" ";
                                                                    if (isCpp()) args += L"*";
                                                                    args += L"eventHandler";
                                                                  }
                                                                  openMethod(voidType(), L"", L"parse", args.c_str());
                                                                  print(leftBrace());
                                                                  increaseIndent();
                                                            #line 4709 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3090 "PrintCLike.cpp.template"
                                                                  print(intVar());
                                                            #line 4713 "PrintCLike.cpp"
  append(L"state");
                                                            #line 3091 "PrintCLike.cpp.template"
                                                                  print(assign());
                                                            #line 4717 "PrintCLike.cpp"
  append(L"initialState");
                                                            #line 3092 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  if (tree || useGlr)
                                                                  {
                                                            #line 4723 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3096 "PrintCLike.cpp.template"
                                                                    print(intVar());
                                                            #line 4727 "PrintCLike.cpp"
  append(L"bw");
                                                            #line 3097 "PrintCLike.cpp.template"
                                                                    print(assign());
                                                                    print(thiz());
                                                            #line 4732 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 3099 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 4736 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3101 "PrintCLike.cpp.template"
                                                                    print(intVar());
                                                            #line 4740 "PrintCLike.cpp"
  append(L"bs");
                                                            #line 3102 "PrintCLike.cpp.template"
                                                                    print(assign());
                                                                    print(thiz());
                                                            #line 4745 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 3104 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                                  if (tree)
                                                                  {
                                                            #line 4752 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3109 "PrintCLike.cpp.template"
                                                                    print(intVar());
                                                            #line 4756 "PrintCLike.cpp"
  append(L"es");
                                                            #line 3110 "PrintCLike.cpp.template"
                                                                    print(assign());
                                                                    print(thiz());
                                                            #line 4761 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 3112 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 4765 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3114 "PrintCLike.cpp.template"
                                                                    print(intVar());
                                                            #line 4769 "PrintCLike.cpp"
  append(L"t");
                                                            #line 3115 "PrintCLike.cpp.template"
                                                                    print(assign());
                                                                    print(thiz());
                                                            #line 4774 "PrintCLike.cpp"
  append(L"top");
                                                            #line 3117 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                            #line 4779 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3120 "PrintCLike.cpp.template"
                                                                  print(intVar());
                                                            #line 4783 "PrintCLike.cpp"
  append(L"action");
                                                            #line 3121 "PrintCLike.cpp.template"
                                                                  print(assign());
                                                                  print(thiz());
                                                            #line 4788 "PrintCLike.cpp"
  append(L"predict(state)");
                                                            #line 3123 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                              }
                                                              if (! (isHaxe() || isScala() || isTypescript()) || ! useGlr)
                                                              {
                                                                printThreadBody1();
                                                              }
                                                              if (isScala())
                                                              {
                                                                if (trace)
                                                                {
                                                            #line 4802 "PrintCLike.cpp"
  append(L"\n");
  append(L"  def setTraceWriter(w: Writer): Unit = {\n");
  append(L"    err = w\n");
  append(L"  }\n");
  append(L"\n");
  append(L"  def writeTrace(content: String): Unit = {\n");
  append(L"    err.write(content)\n");
  append(L"  }\n");
  append(L"\n");
  append(L"  def flushTrace: Unit = {\n");
  append(L"    err.flush\n");
  append(L"  }\n");
                                                            #line 3147 "PrintCLike.cpp.template"
                                                                }
                                                                if (useGlr)
                                                                {
                                                            #line 4819 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var thread: ");
                                                            #line 3151 "PrintCLike.cpp.template"
                                                                  print(className.c_str());
                                                            #line 4824 "PrintCLike.cpp"
  append(L".ParsingThread = null");
                                                            #line 3152 "PrintCLike.cpp.template"
                                                                }
                                                            #line 4828 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var input: String = null");
                                                            #line 3154 "PrintCLike.cpp.template"
                                                                if (! noLexer)
                                                                {
                                                            #line 4834 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var size = 0");
                                                            #line 3157 "PrintCLike.cpp.template"
                                                                }
                                                                if (tree && useGlr)
                                                                {
                                                            #line 4841 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var eventHandler: ");
                                                            #line 3161 "PrintCLike.cpp.template"
                                                                  print(className.c_str());
                                                            #line 4846 "PrintCLike.cpp"
  append(L".BottomUpEventHandler = null");
                                                            #line 3162 "PrintCLike.cpp.template"
                                                                }
                                                                if (noLexer)
                                                                {
                                                            #line 4852 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var lexer: Lexer = null\n");
  append(L"  var token = new Token");
                                                            #line 3167 "PrintCLike.cpp.template"
                                                                }
                                                                if (useGlr)
                                                                {
                                                            #line 4860 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var maxId = 0");
                                                            #line 3171 "PrintCLike.cpp.template"
                                                                }
                                                                if (trace)
                                                                {
                                                            #line 4867 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var err: Writer = new OutputStreamWriter(System.err, \"UTF-8\")");
                                                            #line 3176 "PrintCLike.cpp.template"
                                                                }
                                                            #line 4872 "PrintCLike.cpp"
  append(L"\n");
  append(L"}\n");
  append(L"\n");
  append(L"object ");
                                                            #line 3180 "PrintCLike.cpp.template"
                                                                print(className.c_str());
                                                            #line 4879 "PrintCLike.cpp"
  append(L" {\n");
  append(L"\n");
  append(L"  def getOffendingToken(e: ParseException) = {\n");
  append(L"    if (e.offending < 0) null else TOKEN(e.offending)\n");
  append(L"  }\n");
                                                            #line 3186 "PrintCLike.cpp.template"
                                                                if (tree)
                                                                {
                                                            #line 4888 "PrintCLike.cpp"
  append(L"\n");
  append(L"  def getTerminalName(id: Int) = {\n");
  append(L"    TOKEN(id)\n");
  append(L"  }\n");
  append(L"\n");
  append(L"  def getNonterminalName(id: Int) = {\n");
  append(L"    ");
                                                            #line 3194 "PrintCLike.cpp.template"
                                                                  printSyntheticNamePrefix();
                                                            #line 4898 "PrintCLike.cpp"
  append(L"NONTERMINAL(id)");
                                                            #line 3195 "PrintCLike.cpp.template"
                                                                  printSyntheticNameSuffix();
                                                            #line 4902 "PrintCLike.cpp"
  append(L"\n");
  append(L"  }\n");
                                                            #line 3198 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                            }

                                                            void PrintCLike::printThreadBody1()
                                                            {
                                                              Trace("PrintCLike::printThreadBody1");

                                                              if (isLrParser)
                                                              {
                                                            #line 4916 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3209 "PrintCLike.cpp.template"
                                                                print(intVar());
                                                            #line 4920 "PrintCLike.cpp"
  append(L"nonterminalId");
                                                            #line 3210 "PrintCLike.cpp.template"
                                                                print(assign());
                                                            #line 4924 "PrintCLike.cpp"
  append(L"-1");
                                                            #line 3211 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                if (isHaxe() || isScala() || isPython())
                                                                {
                                                            #line 4930 "PrintCLike.cpp"
  append(L"\n");
  append(L"while ");
                                                            #line 3215 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                                  if (isPython())
                                                                  {
                                                            #line 4937 "PrintCLike.cpp"
  append(L"T");
                                                            #line 3218 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 4943 "PrintCLike.cpp"
  append(L"t");
                                                            #line 3221 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 4947 "PrintCLike.cpp"
  append(L"rue");
                                                            #line 3222 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                }
                                                                else if (isGo())
                                                                {
                                                            #line 4954 "PrintCLike.cpp"
  append(L"\n");
  append(L"for");
                                                            #line 3227 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 4961 "PrintCLike.cpp"
  append(L"\n");
  append(L"for (;;)");
                                                            #line 3231 "PrintCLike.cpp.template"
                                                                }
                                                                print(leftBrace());
                                                                increaseIndent();
                                                                if (trace)
                                                                {
                                                                  if (isCpp())
                                                                  {
                                                            #line 4972 "PrintCLike.cpp"
  append(L"\n");
  append(L"fprintf(stderr, \"  <parse ");
                                                            #line 3239 "PrintCLike.cpp.template"
                                                                    if (useGlr)
                                                                    {
                                                            #line 4978 "PrintCLike.cpp"
  append(L"thread=\\\"%d\\\" offset=\\\"%d\\\" ");
                                                            #line 3241 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 4982 "PrintCLike.cpp"
  append(L"state=\\\"%d\\\" input=\\\"%s%s%s\\\" action=\\\"\",");
                                                            #line 3243 "PrintCLike.cpp.template"
                                                                    if (useGlr)
                                                                    {
                                                            #line 4987 "PrintCLike.cpp"
  append(L"\n");
  append(L"  id,\n");
  append(L"  e0,");
                                                            #line 3247 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 4993 "PrintCLike.cpp"
  append(L"\n");
  append(L"  state,\n");
  append(L"  nonterminalId < 0 ? \"\" : ");
                                                            #line 3250 "PrintCLike.cpp.template"
                                                                    if (stringIntroducer()[0])
                                                                    {
                                                            #line 5000 "PrintCLike.cpp"
  append(L"Utf8Encoder::encode(");
                                                            #line 3252 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 5004 "PrintCLike.cpp"
  append(L"xmlEscape(");
                                                            #line 3253 "PrintCLike.cpp.template"
                                                                    print(nonterminalTableName());
                                                            #line 5008 "PrintCLike.cpp"
  append(L"[nonterminalId], 0).c_str()");
                                                            #line 3254 "PrintCLike.cpp.template"
                                                                    if (stringIntroducer()[0])
                                                                    {
                                                            #line 5013 "PrintCLike.cpp"
  append(L").c_str()");
                                                            #line 3256 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 5017 "PrintCLike.cpp"
  append(L",\n");
  append(L"  nonterminalId < 0 || l1 <= 0 ? \"\" : \" \",\n");
  append(L"  l1 <= 0 ? \"\" : ");
                                                            #line 3259 "PrintCLike.cpp.template"
                                                                    if (stringIntroducer()[0])
                                                                    {
                                                            #line 5024 "PrintCLike.cpp"
  append(L"Utf8Encoder::encode(");
                                                            #line 3261 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 5028 "PrintCLike.cpp"
  append(L"xmlEscape(lookaheadString().c_str(), 0).c_str()");
                                                            #line 3262 "PrintCLike.cpp.template"
                                                                    if (stringIntroducer()[0])
                                                                    {
                                                            #line 5033 "PrintCLike.cpp"
  append(L").c_str()");
                                                            #line 3264 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 5037 "PrintCLike.cpp"
  append(L");\n");
                                                            #line 3266 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                                    if (isHaxe())
                                                                    {
                                                            #line 5045 "PrintCLike.cpp"
  append(L"\n");
  append(L"var traceLine = ");
                                                            #line 3272 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 5052 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3276 "PrintCLike.cpp.template"
                                                                      print(writeTrace());
                                                                    }
                                                            #line 5057 "PrintCLike.cpp"
  append(L"\"  <parse ");
                                                            #line 3278 "PrintCLike.cpp.template"
                                                                    if (useGlr)
                                                                    {
                                                            #line 5062 "PrintCLike.cpp"
  append(L"thread=\\\"\" + ");
                                                            #line 3280 "PrintCLike.cpp.template"
                                                                      if (isGo())
                                                                      {
                                                            #line 5067 "PrintCLike.cpp"
  append(L"strconv.Itoa(");
                                                            #line 3282 "PrintCLike.cpp.template"
                                                                      }
                                                                      else if (isPython())
                                                                      {
                                                            #line 5073 "PrintCLike.cpp"
  append(L"str(");
                                                            #line 3285 "PrintCLike.cpp.template"
                                                                      }
                                                                      print(thiz());
                                                            #line 5078 "PrintCLike.cpp"
  append(L"id");
                                                            #line 3287 "PrintCLike.cpp.template"
                                                                      if (isGo() || isPython())
                                                                      {
                                                            #line 5083 "PrintCLike.cpp"
  append(L")");
                                                            #line 3289 "PrintCLike.cpp.template"
                                                                      }
                                                            #line 5087 "PrintCLike.cpp"
  append(L" + \"\\\" offset=\\\"\" + ");
                                                            #line 3290 "PrintCLike.cpp.template"
                                                                      if (isGo())
                                                                      {
                                                            #line 5092 "PrintCLike.cpp"
  append(L"strconv.Itoa(");
                                                            #line 3292 "PrintCLike.cpp.template"
                                                                      }
                                                                      else if (isPython())
                                                                      {
                                                            #line 5098 "PrintCLike.cpp"
  append(L"str(");
                                                            #line 3295 "PrintCLike.cpp.template"
                                                                      }
                                                                      print(thiz());
                                                            #line 5103 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 3297 "PrintCLike.cpp.template"
                                                                      if (isGo() || isPython())
                                                                      {
                                                            #line 5108 "PrintCLike.cpp"
  append(L")");
                                                            #line 3299 "PrintCLike.cpp.template"
                                                                      }
                                                            #line 5112 "PrintCLike.cpp"
  append(L" + \"\\\" ");
                                                            #line 3300 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 5116 "PrintCLike.cpp"
  append(L"state=\\\"\" + ");
                                                            #line 3301 "PrintCLike.cpp.template"
                                                                    if (isGo())
                                                                    {
                                                            #line 5121 "PrintCLike.cpp"
  append(L"strconv.Itoa(");
                                                            #line 3303 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (isPython())
                                                                    {
                                                            #line 5127 "PrintCLike.cpp"
  append(L"str(");
                                                            #line 3306 "PrintCLike.cpp.template"
                                                                    }
                                                                    if (useGlr) print(thiz());
                                                            #line 5132 "PrintCLike.cpp"
  append(L"state");
                                                            #line 3308 "PrintCLike.cpp.template"
                                                                    if (isGo() || isPython())
                                                                    {
                                                            #line 5137 "PrintCLike.cpp"
  append(L")");
                                                            #line 3310 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 5141 "PrintCLike.cpp"
  append(L" + \"\\\" input=\\\"\"");
                                                            #line 3311 "PrintCLike.cpp.template"
                                                                    print(endWriteTrace());
                                                                    print(semicolon());
                                                            #line 5146 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 3315 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                            #line 5151 "PrintCLike.cpp"
  append(L"nonterminalId >= 0");
                                                            #line 3316 "PrintCLike.cpp.template"
                                                                    print(ifRightParen());
                                                                    print(leftBrace());
                                                            #line 5156 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3319 "PrintCLike.cpp.template"
                                                                    print(writeTrace());
                                                                    print(staticPrefix());
                                                            #line 5162 "PrintCLike.cpp"
  append(L"xmlEscape(");
                                                            #line 3321 "PrintCLike.cpp.template"
                                                                    print(staticPrefix());
                                                                    print(nonterminalTableName());
                                                                    print(leftbracket());
                                                            #line 5168 "PrintCLike.cpp"
  append(L"nonterminalId");
                                                            #line 3324 "PrintCLike.cpp.template"
                                                                    print(rightbracket());
                                                            #line 5172 "PrintCLike.cpp"
  append(L")");
                                                            #line 3325 "PrintCLike.cpp.template"
                                                                    print(endWriteTrace());
                                                                    print(semicolon());
                                                            #line 5177 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 3328 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                                    print(thiz());
                                                            #line 5183 "PrintCLike.cpp"
  append(L"l1 != 0");
                                                            #line 3330 "PrintCLike.cpp.template"
                                                                    print(ifRightParen());
                                                                    printIndented(1, leftBrace());
                                                            #line 5188 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 3333 "PrintCLike.cpp.template"
                                                                    print(writeTrace());
                                                            #line 5193 "PrintCLike.cpp"
  append(L"\" \"");
                                                            #line 3334 "PrintCLike.cpp.template"
                                                                    print(endWriteTrace());
                                                                    print(semicolon());
                                                                    increaseIndent();
                                                                    print(rightBrace());
                                                                    decreaseIndent();
                                                                    print(rightBrace());
                                                            #line 5202 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3341 "PrintCLike.cpp.template"
                                                                    print(writeTrace());
                                                                    print(staticPrefix());
                                                            #line 5207 "PrintCLike.cpp"
  append(L"xmlEscape(");
                                                            #line 3343 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 5211 "PrintCLike.cpp"
  append(L"lookaheadString");
                                                            #line 3344 "PrintCLike.cpp.template"
                                                                    if (! isScala()) print(L"()");
                                                            #line 5215 "PrintCLike.cpp"
  append(L") + \"\\\" action=\\\"\"");
                                                            #line 3345 "PrintCLike.cpp.template"
                                                                    print(endWriteTrace());
                                                                    print(semicolon());
                                                                  }
                                                                }
                                                            #line 5222 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3350 "PrintCLike.cpp.template"
                                                                print(intVal());
                                                            #line 5226 "PrintCLike.cpp"
  append(L"argument");
                                                            #line 3351 "PrintCLike.cpp.template"
                                                                print(assign());
                                                                if (useGlr) print(thiz());
                                                            #line 5231 "PrintCLike.cpp"
  append(L"action >> ");
                                                            #line 3353 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(grammar->states->dominoBits + LrStates::actionBits));
                                                                print(semicolon());
                                                            #line 5236 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3356 "PrintCLike.cpp.template"
                                                                print(intVal());
                                                            #line 5240 "PrintCLike.cpp"
  append(L"lookback");
                                                            #line 3357 "PrintCLike.cpp.template"
                                                                print(assign());
                                                            #line 5244 "PrintCLike.cpp"
  append(L"(");
                                                            #line 3358 "PrintCLike.cpp.template"
                                                                if (useGlr) print(thiz());
                                                            #line 5248 "PrintCLike.cpp"
  append(L"action >> ");
                                                            #line 3359 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>((int) LrStates::actionBits));
                                                            #line 5252 "PrintCLike.cpp"
  append(L") & ");
                                                            #line 3360 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>((1 << grammar->states->dominoBits) -1));
                                                                print(semicolon());
                                                            #line 5257 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3363 "PrintCLike.cpp.template"
                                                                print(intVar());
                                                            #line 5261 "PrintCLike.cpp"
  append(L"shift");
                                                            #line 3364 "PrintCLike.cpp.template"
                                                                print(assign());
                                                            #line 5265 "PrintCLike.cpp"
  append(L"-1");
                                                            #line 3365 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 5269 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3367 "PrintCLike.cpp.template"
                                                                print(intVar());
                                                            #line 5273 "PrintCLike.cpp"
  append(L"reduce");
                                                            #line 3368 "PrintCLike.cpp.template"
                                                                print(assign());
                                                            #line 5277 "PrintCLike.cpp"
  append(L"-1");
                                                            #line 3369 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 5281 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3371 "PrintCLike.cpp.template"
                                                                print(intVar());
                                                            #line 5285 "PrintCLike.cpp"
  append(L"symbols");
                                                            #line 3372 "PrintCLike.cpp.template"
                                                                print(assign());
                                                            #line 5289 "PrintCLike.cpp"
  append(L"-1");
                                                            #line 3373 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                if (useGlr)
                                                                {
                                                            #line 5295 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3377 "PrintCLike.cpp.template"
                                                                  print(intVar());
                                                            #line 5299 "PrintCLike.cpp"
  append(L"pos");
                                                            #line 3378 "PrintCLike.cpp.template"
                                                                  print(assign());
                                                            #line 5303 "PrintCLike.cpp"
  append(L"-1");
                                                            #line 3379 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                if (isPython())
                                                                {
                                                            #line 5310 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3384 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 5314 "PrintCLike.cpp"
  append(L"action &= ");
                                                            #line 3385 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>((int) LrStates::actionMask));
                                                                }
                                                                else
                                                                {
                                                            #line 5321 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3390 "PrintCLike.cpp.template"
                                                                  if (! isScala())
                                                                  {
                                                            #line 5326 "PrintCLike.cpp"
  append(L"switch ");
                                                            #line 3392 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(ifLeftParen());
                                                                  if (useGlr) print(thiz());
                                                            #line 5332 "PrintCLike.cpp"
  append(L"action & ");
                                                            #line 3395 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>((int) LrStates::actionMask));
                                                                  print(ifRightParen());
                                                                  if (isScala())
                                                                  {
                                                            #line 5339 "PrintCLike.cpp"
  append(L" match");
                                                            #line 3399 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(leftBrace());
                                                                }
                                                                if (isPython())
                                                                {
                                                            #line 5347 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 3405 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 5352 "PrintCLike.cpp"
  append(L"action == ");
                                                            #line 3406 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 5358 "PrintCLike.cpp"
  append(L"\n");
  append(L"case ");
                                                            #line 3410 "PrintCLike.cpp.template"
                                                                }
                                                                print(format.toString<wchar_t>((int) LrStates::SHIFT));
                                                                print(caseIntroducer());
                                                            #line 5365 "PrintCLike.cpp"
  append(L" ");
                                                            #line 3413 "PrintCLike.cpp.template"
                                                                print(inlineCommentIntroducer());
                                                            #line 5369 "PrintCLike.cpp"
  append(L"SHIFT\n");
  append(L"  shift = argument");
                                                            #line 3415 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                if (! isHaxe() && ! isScala() && ! isGo() && ! isPython())
                                                                {
                                                            #line 5376 "PrintCLike.cpp"
  append(L"\n");
  append(L"  break");
                                                            #line 3419 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                            #line 5382 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3422 "PrintCLike.cpp.template"
                                                                if (isPython())
                                                                {
                                                            #line 5387 "PrintCLike.cpp"
  append(L"\n");
  append(L"elif ");
                                                            #line 3425 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 5392 "PrintCLike.cpp"
  append(L"action == ");
                                                            #line 3426 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 5398 "PrintCLike.cpp"
  append(L"\n");
  append(L"case ");
                                                            #line 3430 "PrintCLike.cpp.template"
                                                                }
                                                                print(format.toString<wchar_t>((int) LrStates::REDUCE));
                                                                print(caseIntroducer());
                                                            #line 5405 "PrintCLike.cpp"
  append(L" ");
                                                            #line 3433 "PrintCLike.cpp.template"
                                                                print(inlineCommentIntroducer());
                                                            #line 5409 "PrintCLike.cpp"
  append(L"REDUCE\n");
  append(L"  reduce = argument");
                                                            #line 3435 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 5414 "PrintCLike.cpp"
  append(L"\n");
  append(L"  symbols = lookback");
                                                            #line 3437 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                if (! isHaxe() && ! isScala() && ! isGo() && ! isPython())
                                                                {
                                                            #line 5421 "PrintCLike.cpp"
  append(L"\n");
  append(L"  break");
                                                            #line 3441 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                if (grammar->states->hasLookback)
                                                                {
                                                            #line 5429 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3446 "PrintCLike.cpp.template"
                                                                  if (isPython())
                                                                  {
                                                            #line 5434 "PrintCLike.cpp"
  append(L"\n");
  append(L"elif ");
                                                            #line 3449 "PrintCLike.cpp.template"
                                                                    if (useGlr) print(thiz());
                                                            #line 5439 "PrintCLike.cpp"
  append(L"action == ");
                                                            #line 3450 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 5445 "PrintCLike.cpp"
  append(L"\n");
  append(L"case ");
                                                            #line 3454 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(format.toString<wchar_t>((int) LrStates::REDUCE_LOOKBACK));
                                                                  print(caseIntroducer());
                                                            #line 5452 "PrintCLike.cpp"
  append(L" ");
                                                            #line 3457 "PrintCLike.cpp.template"
                                                                  print(inlineCommentIntroducer());
                                                            #line 5456 "PrintCLike.cpp"
  append(L"REDUCE+LOOKBACK\n");
  append(L"  reduce = argument");
                                                            #line 3459 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 5461 "PrintCLike.cpp"
  append(L"\n");
  append(L"  symbols = ");
                                                            #line 3461 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                                  if (useGlr)
                                                                  {
                                                            #line 5468 "PrintCLike.cpp"
  append(L"stack");
                                                            #line 3464 "PrintCLike.cpp.template"
                                                                    if (isTypescript()) print(L"!");
                                                                    print(arrow());
                                                                  }
                                                                  if (isGo() && useGlr)
                                                                  {
                                                            #line 5476 "PrintCLike.cpp"
  append(L"Count");
                                                            #line 3469 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 5482 "PrintCLike.cpp"
  append(L"count");
                                                            #line 3472 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 5486 "PrintCLike.cpp"
  append(L"(lookback)");
                                                            #line 3473 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  if (! isHaxe() && ! isScala() && ! isGo() && ! isPython())
                                                                  {
                                                            #line 5492 "PrintCLike.cpp"
  append(L"\n");
  append(L"  break");
                                                            #line 3477 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                                }
                                                            #line 5499 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3481 "PrintCLike.cpp.template"
                                                                if (isPython())
                                                                {
                                                            #line 5504 "PrintCLike.cpp"
  append(L"\n");
  append(L"elif ");
                                                            #line 3484 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 5509 "PrintCLike.cpp"
  append(L"action == ");
                                                            #line 3485 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 5515 "PrintCLike.cpp"
  append(L"\n");
  append(L"case ");
                                                            #line 3489 "PrintCLike.cpp.template"
                                                                }
                                                                print(format.toString<wchar_t>((int) LrStates::SHIFT_REDUCE));
                                                                print(caseIntroducer());
                                                            #line 5522 "PrintCLike.cpp"
  append(L" ");
                                                            #line 3492 "PrintCLike.cpp.template"
                                                                print(inlineCommentIntroducer());
                                                            #line 5526 "PrintCLike.cpp"
  append(L"SHIFT+REDUCE\n");
  append(L"  shift = ");
                                                            #line 3494 "PrintCLike.cpp.template"
                                                                if (useGlr) print(thiz());
                                                            #line 5531 "PrintCLike.cpp"
  append(L"state");
                                                            #line 3495 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 5535 "PrintCLike.cpp"
  append(L"\n");
  append(L"  reduce = argument");
                                                            #line 3497 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 5540 "PrintCLike.cpp"
  append(L"\n");
  append(L"  symbols = lookback + 1");
                                                            #line 3499 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                if (! isHaxe() && ! isScala() && ! isGo() && ! isPython())
                                                                {
                                                            #line 5547 "PrintCLike.cpp"
  append(L"\n");
  append(L"  break");
                                                            #line 3503 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                if (grammar->states->hasLookback)
                                                                {
                                                            #line 5555 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3508 "PrintCLike.cpp.template"
                                                                  if (isPython())
                                                                  {
                                                            #line 5560 "PrintCLike.cpp"
  append(L"\n");
  append(L"elif ");
                                                            #line 3511 "PrintCLike.cpp.template"
                                                                    if (useGlr) print(thiz());
                                                            #line 5565 "PrintCLike.cpp"
  append(L"action == ");
                                                            #line 3512 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 5571 "PrintCLike.cpp"
  append(L"\n");
  append(L"case ");
                                                            #line 3516 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(format.toString<wchar_t>((int) LrStates::SHIFT_REDUCE_LOOKBACK));
                                                                  print(caseIntroducer());
                                                            #line 5578 "PrintCLike.cpp"
  append(L" ");
                                                            #line 3519 "PrintCLike.cpp.template"
                                                                  print(inlineCommentIntroducer());
                                                            #line 5582 "PrintCLike.cpp"
  append(L"SHIFT+REDUCE+LOOKBACK\n");
  append(L"  shift = ");
                                                            #line 3521 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 5587 "PrintCLike.cpp"
  append(L"state");
                                                            #line 3522 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 5591 "PrintCLike.cpp"
  append(L"\n");
  append(L"  reduce = argument");
                                                            #line 3524 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 5596 "PrintCLike.cpp"
  append(L"\n");
  append(L"  symbols = ");
                                                            #line 3526 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                                  if (useGlr)
                                                                  {
                                                            #line 5603 "PrintCLike.cpp"
  append(L"stack");
                                                            #line 3529 "PrintCLike.cpp.template"
                                                                    if (isTypescript()) print(L"!");
                                                                    print(arrow());
                                                                  }
                                                                  if (isGo() && useGlr)
                                                                  {
                                                            #line 5611 "PrintCLike.cpp"
  append(L"Count");
                                                            #line 3534 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 5617 "PrintCLike.cpp"
  append(L"count");
                                                            #line 3537 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 5621 "PrintCLike.cpp"
  append(L"(lookback) + 1");
                                                            #line 3538 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  if (! isHaxe() && ! isScala() && ! isGo() && ! isPython())
                                                                  {
                                                            #line 5627 "PrintCLike.cpp"
  append(L"\n");
  append(L"  break");
                                                            #line 3542 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                                }
                                                            #line 5634 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3546 "PrintCLike.cpp.template"
                                                                if (isPython())
                                                                {
                                                            #line 5639 "PrintCLike.cpp"
  append(L"\n");
  append(L"elif ");
                                                            #line 3549 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 5644 "PrintCLike.cpp"
  append(L"action == ");
                                                            #line 3550 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 5650 "PrintCLike.cpp"
  append(L"\n");
  append(L"case ");
                                                            #line 3554 "PrintCLike.cpp.template"
                                                                }
                                                                print(format.toString<wchar_t>((int) LrStates::SHIFT_ACCEPT));
                                                                print(caseIntroducer());
                                                            #line 5657 "PrintCLike.cpp"
  append(L" ");
                                                            #line 3557 "PrintCLike.cpp.template"
                                                                print(inlineCommentIntroducer());
                                                            #line 5661 "PrintCLike.cpp"
  append(L"ACCEPT");
                                                            #line 3558 "PrintCLike.cpp.template"
                                                                if (trace)
                                                                {
                                                                  if (isCpp())
                                                                  {
                                                            #line 5668 "PrintCLike.cpp"
  append(L"\n");
  append(L"  fprintf(stderr, ");
                                                            #line 3563 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 5675 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3567 "PrintCLike.cpp.template"
                                                                    print(writeTrace());
                                                                  }
                                                            #line 5681 "PrintCLike.cpp"
  append(L"\"accept\\\"/>");
                                                            #line 3569 "PrintCLike.cpp.template"
                                                                  if (! isHaxe())
                                                                  {
                                                            #line 5686 "PrintCLike.cpp"
  append(L"\\n");
                                                            #line 3571 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 5690 "PrintCLike.cpp"
  append(L"\"");
                                                            #line 3572 "PrintCLike.cpp.template"
                                                                  print(endWriteTrace());
                                                                  print(semicolon());
                                                                  if (isHaxe())
                                                                  {
                                                            #line 5697 "PrintCLike.cpp"
  append(L"\n");
  append(L"  trace(traceLine);");
                                                            #line 3577 "PrintCLike.cpp.template"
                                                                  }
                                                                }
                                                                if (useGlr)
                                                                {
                                                            #line 5705 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3582 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 5710 "PrintCLike.cpp"
  append(L"accepted = ");
                                                            #line 3583 "PrintCLike.cpp.template"
                                                                  if (isPython())
                                                                  {
                                                            #line 5715 "PrintCLike.cpp"
  append(L"T");
                                                            #line 3585 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 5721 "PrintCLike.cpp"
  append(L"t");
                                                            #line 3588 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 5725 "PrintCLike.cpp"
  append(L"rue");
                                                            #line 3589 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 5729 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3591 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 5734 "PrintCLike.cpp"
  append(L"action = 0");
                                                            #line 3592 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 5738 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return ");
                                                            #line 3594 "PrintCLike.cpp.template"
                                                                  if (isHaxe() || isTypescript() || isPython()) print(staticPrefix());
                                                            #line 5743 "PrintCLike.cpp"
  append(L"ACCEPTED");
                                                            #line 3595 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                else
                                                                {
                                                            #line 5750 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return");
                                                            #line 3600 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }

                                                                if (useGlr)
                                                                {
                                                            #line 5759 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3606 "PrintCLike.cpp.template"
                                                                  if (isPython())
                                                                  {
                                                            #line 5764 "PrintCLike.cpp"
  append(L"\n");
  append(L"elif ");
                                                            #line 3609 "PrintCLike.cpp.template"
                                                                    if (useGlr) print(thiz());
                                                            #line 5769 "PrintCLike.cpp"
  append(L"action == ");
                                                            #line 3610 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 5775 "PrintCLike.cpp"
  append(L"\n");
  append(L"case ");
                                                            #line 3614 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(format.toString<wchar_t>((int) LrStates::FORK));
                                                                  print(caseIntroducer());
                                                            #line 5782 "PrintCLike.cpp"
  append(L" ");
                                                            #line 3617 "PrintCLike.cpp.template"
                                                                  print(inlineCommentIntroducer());
                                                            #line 5786 "PrintCLike.cpp"
  append(L"FORK");
                                                            #line 3618 "PrintCLike.cpp.template"
                                                                  if (trace)
                                                                  {
                                                                    if (isCpp())
                                                                    {
                                                            #line 5793 "PrintCLike.cpp"
  append(L"\n");
  append(L"  fprintf(stderr, \"fork\\\"/>\\n\");");
                                                            #line 3623 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 5800 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3627 "PrintCLike.cpp.template"
                                                                      print(writeTrace());
                                                            #line 5805 "PrintCLike.cpp"
  append(L"\"fork\\\"/>");
                                                            #line 3628 "PrintCLike.cpp.template"
                                                                      if (! isHaxe())
                                                                      {
                                                            #line 5810 "PrintCLike.cpp"
  append(L"\\n\"");
                                                            #line 3630 "PrintCLike.cpp.template"
                                                                        print(endWriteTrace());
                                                                        print(semicolon());
                                                                      }
                                                                      else
                                                                      {
                                                            #line 5818 "PrintCLike.cpp"
  append(L"\";\n");
  append(L"  trace(traceLine);");
                                                            #line 3636 "PrintCLike.cpp.template"
                                                                      }
                                                                    }
                                                                  }
                                                                  if (isGo())
                                                                  {
                                                            #line 5827 "PrintCLike.cpp"
  append(L"\n");
  append(L"  heap.Push(this.threads, new(ParsingThread).copy(this, appendix[argument]))");
                                                            #line 3643 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isPython())
                                                                  {
                                                            #line 5834 "PrintCLike.cpp"
  append(L"\n");
  append(L"  forked = ");
                                                            #line 3647 "PrintCLike.cpp.template"
                                                                    print(staticPrefix());
                                                            #line 5839 "PrintCLike.cpp"
  append(L"ParsingThread().copy(self, ");
                                                            #line 3648 "PrintCLike.cpp.template"
                                                                    print(staticPrefix());
                                                            #line 5843 "PrintCLike.cpp"
  append(L"APPENDIX[argument])\n");
  append(L"  heapq.heappush(self.threads, (False, forked.e0, forked.id, forked))");
                                                            #line 3651 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 5850 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3655 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 5855 "PrintCLike.cpp"
  append(L"threads");
                                                            #line 3656 "PrintCLike.cpp.template"
                                                                    if (isCpp())
                                                                    {
                                                            #line 5860 "PrintCLike.cpp"
  append(L"->push(");
                                                            #line 3658 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (isScala())
                                                                    {
                                                            #line 5866 "PrintCLike.cpp"
  append(L" += ");
                                                            #line 3661 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 5872 "PrintCLike.cpp"
  append(L".offer(");
                                                            #line 3664 "PrintCLike.cpp.template"
                                                                    }
                                                                    if (isCpp() || isScala()) print(L"(");
                                                            #line 5877 "PrintCLike.cpp"
  append(L"new ParsingThread");
                                                            #line 3666 "PrintCLike.cpp.template"
                                                                    if (! isScala()) print(L"()");
                                                                    if (isCpp() || isScala()) print(L")");
                                                                    print(arrow());
                                                            #line 5883 "PrintCLike.cpp"
  append(L"copy(this");
                                                            #line 3669 "PrintCLike.cpp.template"
                                                                    if (isJavascript())
                                                                    {
                                                            #line 5888 "PrintCLike.cpp"
  append(L"Thread");
                                                            #line 3671 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 5892 "PrintCLike.cpp"
  append(L", ");
                                                            #line 3672 "PrintCLike.cpp.template"
                                                                    print(staticPrefix());
                                                            #line 5896 "PrintCLike.cpp"
  append(L"APPENDIX");
                                                            #line 3673 "PrintCLike.cpp.template"
                                                                    print(leftbracket());
                                                            #line 5900 "PrintCLike.cpp"
  append(L"argument");
                                                            #line 3674 "PrintCLike.cpp.template"
                                                                    print(rightbracket());
                                                            #line 5904 "PrintCLike.cpp"
  append(L")");
                                                            #line 3675 "PrintCLike.cpp.template"
                                                                    if (! isScala()) print(L")");
                                                                    print(semicolon());
                                                                  }
                                                            #line 5910 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3679 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 5915 "PrintCLike.cpp"
  append(L"action = ");
                                                            #line 3680 "PrintCLike.cpp.template"
                                                                  print(staticPrefix());
                                                                  if (isGo())
                                                                  {
                                                            #line 5921 "PrintCLike.cpp"
  append(L"appendix");
                                                            #line 3683 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 5927 "PrintCLike.cpp"
  append(L"APPENDIX");
                                                            #line 3686 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(leftbracket());
                                                            #line 5932 "PrintCLike.cpp"
  append(L"argument + 1");
                                                            #line 3688 "PrintCLike.cpp.template"
                                                                  print(rightbracket());
                                                                  print(semicolon());
                                                            #line 5937 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return ");
                                                            #line 3691 "PrintCLike.cpp.template"
                                                                  if (isHaxe() || isTypescript() || isPython()) print(staticPrefix());
                                                            #line 5942 "PrintCLike.cpp"
  append(L"PARSING");
                                                            #line 3692 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                            #line 5947 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3695 "PrintCLike.cpp.template"
                                                                if (isPython())
                                                                {
                                                            #line 5952 "PrintCLike.cpp"
  append(L"\n");
  append(L"else");
                                                            #line 3698 "PrintCLike.cpp.template"
                                                                }
                                                                else if (isScala())
                                                                {
                                                            #line 5959 "PrintCLike.cpp"
  append(L"\n");
  append(L"case _");
                                                            #line 3702 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 5966 "PrintCLike.cpp"
  append(L"\n");
  append(L"default");
                                                            #line 3706 "PrintCLike.cpp.template"
                                                                }
                                                                print(caseIntroducer());
                                                            #line 5972 "PrintCLike.cpp"
  append(L" ");
                                                            #line 3708 "PrintCLike.cpp.template"
                                                                print(inlineCommentIntroducer());
                                                            #line 5976 "PrintCLike.cpp"
  append(L"ERROR");
                                                            #line 3709 "PrintCLike.cpp.template"
                                                                if (useGlr)
                                                                {
                                                                  if (trace)
                                                                  {
                                                                    if (isCpp())
                                                                    {
                                                            #line 5985 "PrintCLike.cpp"
  append(L"\n");
  append(L"  fprintf(stderr, \"fail\\\"/>\\n\");");
                                                            #line 3716 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 5992 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3720 "PrintCLike.cpp.template"
                                                                      print(writeTrace());
                                                            #line 5997 "PrintCLike.cpp"
  append(L"\"fail\\\"/>");
                                                            #line 3721 "PrintCLike.cpp.template"
                                                                      if (! isHaxe())
                                                                      {
                                                            #line 6002 "PrintCLike.cpp"
  append(L"\\n\"");
                                                            #line 3723 "PrintCLike.cpp.template"
                                                                        print(endWriteTrace());
                                                                        print(semicolon());
                                                                      }
                                                                      else
                                                                      {
                                                            #line 6010 "PrintCLike.cpp"
  append(L"\";\n");
  append(L"  trace(traceLine);");
                                                            #line 3729 "PrintCLike.cpp.template"
                                                                      }
                                                                    }
                                                                  }
                                                            #line 6017 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return ");
                                                            #line 3733 "PrintCLike.cpp.template"
                                                                  if (isHaxe() || isTypescript() || isPython()) print(staticPrefix());
                                                            #line 6022 "PrintCLike.cpp"
  append(L"ERROR");
                                                            #line 3734 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                else
                                                                {
                                                            #line 6029 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3739 "PrintCLike.cpp.template"
                                                                  print(beginThrowStmt());
                                                                  print(thiz());
                                                            #line 6035 "PrintCLike.cpp"
  append(L"b1, ");
                                                            #line 3741 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6039 "PrintCLike.cpp"
  append(L"e1, ");
                                                            #line 3742 "PrintCLike.cpp.template"
                                                                  print(staticPrefix());
                                                                  if (isGo())
                                                                  {
                                                            #line 6045 "PrintCLike.cpp"
  append(L"tokenset");
                                                            #line 3745 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6051 "PrintCLike.cpp"
  append(L"TOKENSET");
                                                            #line 3748 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(leftbracket());
                                                            #line 6056 "PrintCLike.cpp"
  append(L"state");
                                                            #line 3750 "PrintCLike.cpp.template"
                                                                  print(rightbracket());
                                                            #line 6060 "PrintCLike.cpp"
  append(L" + 1, ");
                                                            #line 3751 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6064 "PrintCLike.cpp"
  append(L"l1, -1");
                                                            #line 3752 "PrintCLike.cpp.template"
                                                                  print(endThrowStmt());
                                                                  print(semicolon());
                                                                }
                                                                print(rightBrace());
                                                            #line 6071 "PrintCLike.cpp"
  append(L"\n");
  append(L"\n");
  append(L"if ");
                                                            #line 3758 "PrintCLike.cpp.template"
                                                                print(ifLeftParen());
                                                            #line 6077 "PrintCLike.cpp"
  append(L"shift >= 0");
                                                            #line 3759 "PrintCLike.cpp.template"
                                                                print(ifRightParen());
                                                                print(leftBrace());
                                                                if (trace)
                                                                {
                                                                  if (isCpp())
                                                                  {
                                                            #line 6086 "PrintCLike.cpp"
  append(L"\n");
  append(L"  fprintf(stderr, ");
                                                            #line 3766 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6093 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3770 "PrintCLike.cpp.template"
                                                                    print(writeTrace());
                                                                  }
                                                            #line 6099 "PrintCLike.cpp"
  append(L"\"shift\"");
                                                            #line 3772 "PrintCLike.cpp.template"
                                                                  print(endWriteTrace());
                                                                  print(semicolon());
                                                                }
                                                            #line 6105 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 3776 "PrintCLike.cpp.template"
                                                                print(ifLeftParen());
                                                            #line 6110 "PrintCLike.cpp"
  append(L"nonterminalId < 0");
                                                            #line 3777 "PrintCLike.cpp.template"
                                                                print(ifRightParen());
                                                                printIndented(1, leftBrace());
                                                                if (resolvesAmbiguity)
                                                                {
                                                            #line 6117 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 3782 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6122 "PrintCLike.cpp"
  append(L"eventCount");
                                                            #line 3783 "PrintCLike.cpp.template"
                                                                  print(incrementOp());
                                                                  print(semicolon());
                                                                }
                                                                if (tree)
                                                                {
                                                            #line 6130 "PrintCLike.cpp"
  append(L"\n");
  append(L"    if ");
                                                            #line 3789 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                                  if (useGlr) print(thiz());
                                                            #line 6136 "PrintCLike.cpp"
  append(L"eventHandler != ");
                                                            #line 3791 "PrintCLike.cpp.template"
                                                                  print(nullPtr());
                                                                  if (shiftAmbiguity)
                                                                  {
                                                                    print(isPython() ? L" or not " : L" || ! ");
                                                                    print(thiz());
                                                                    print(isGo() ? L"IsUnambiguous" : L"isUnambiguous");
                                                                    if (! isScala()) print(L"()");
                                                                  }
                                                                  print(ifRightParen());
                                                                  printIndented(2, leftBrace());
                                                                  if (useGlr)
                                                                  {
                                                            #line 6151 "PrintCLike.cpp"
  append(L"\n");
  append(L"      if ");
                                                            #line 3804 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                                    print(thiz());
                                                                    if (isGo())
                                                                    {
                                                            #line 6159 "PrintCLike.cpp"
  append(L"IsUnambiguous");
                                                            #line 3808 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 6165 "PrintCLike.cpp"
  append(L"isUnambiguous");
                                                            #line 3811 "PrintCLike.cpp.template"
                                                                    }
                                                                    if (! isScala()) print(L"()");
                                                                    print(ifRightParen());
                                                                    printIndented(3, leftBrace());
                                                                    increaseIndent();
                                                                  }
                                                            #line 6174 "PrintCLike.cpp"
  append(L"\n");
  append(L"      ");
                                                            #line 3818 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 6179 "PrintCLike.cpp"
  append(L"eventHandler");
                                                            #line 3819 "PrintCLike.cpp.template"
                                                                  if (shiftAmbiguity && isTypescript()) print(L"!");
                                                                  print(arrow());
                                                                  if (isGo())
                                                                  {
                                                            #line 6186 "PrintCLike.cpp"
  append(L"T");
                                                            #line 3823 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6192 "PrintCLike.cpp"
  append(L"t");
                                                            #line 3826 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 6196 "PrintCLike.cpp"
  append(L"erminal(");
                                                            #line 3827 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6200 "PrintCLike.cpp"
  append(L"l1, ");
                                                            #line 3828 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6204 "PrintCLike.cpp"
  append(L"b1, ");
                                                            #line 3829 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6208 "PrintCLike.cpp"
  append(L"e1)");
                                                            #line 3830 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  if (! useGlr)
                                                                  {
                                                                    increaseIndent(2);
                                                                    print(rightBrace());
                                                                    decreaseIndent(2);
                                                                  }
                                                                  else
                                                                  {
                                                                    decreaseIndent();
                                                            #line 6221 "PrintCLike.cpp"
  append(L"\n");
  append(L"      ");
                                                            #line 3841 "PrintCLike.cpp.template"
                                                                    printIndented(3, elseWithBraces());
                                                            #line 6226 "PrintCLike.cpp"
  append(L"\n");
  append(L"        ");
                                                            #line 3843 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 6231 "PrintCLike.cpp"
  append(L"deferredEvent = ");
                                                            #line 3844 "PrintCLike.cpp.template"
                                                                    if (isGo())
                                                                    {
                                                            #line 6236 "PrintCLike.cpp"
  append(L"&TerminalEvent{&AbstractDeferredEvent{");
                                                            #line 3846 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                                      if (! isPython())
                                                                      {
                                                            #line 6244 "PrintCLike.cpp"
  append(L"new ");
                                                            #line 3851 "PrintCLike.cpp.template"
                                                                      }
                                                                      if (! isHaxe() && ! isTypescript()) print(staticPrefix());
                                                                      if (isJavascript() || isTypescript())
                                                                      {
                                                            #line 6251 "PrintCLike.cpp"
  append(L"DeferredEvent");
                                                            #line 3855 "PrintCLike.cpp.template"
                                                                      }
                                                                      else
                                                                      {
                                                            #line 6257 "PrintCLike.cpp"
  append(L"TerminalEvent");
                                                            #line 3858 "PrintCLike.cpp.template"
                                                                      }
                                                            #line 6261 "PrintCLike.cpp"
  append(L"(");
                                                            #line 3859 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(thiz());
                                                            #line 6266 "PrintCLike.cpp"
  append(L"deferredEvent, ");
                                                            #line 3861 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 6270 "PrintCLike.cpp"
  append(L"l1, ");
                                                            #line 3862 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 6274 "PrintCLike.cpp"
  append(L"b1, ");
                                                            #line 3863 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 6278 "PrintCLike.cpp"
  append(L"e1");
                                                            #line 3864 "PrintCLike.cpp.template"
                                                                    if (isTypescript())
                                                                    {
                                                            #line 6283 "PrintCLike.cpp"
  append(L", -1");
                                                            #line 3866 "PrintCLike.cpp.template"
                                                                    }
                                                                    if (isGo())
                                                                    {
                                                            #line 6289 "PrintCLike.cpp"
  append(L"}}");
                                                            #line 3870 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 6295 "PrintCLike.cpp"
  append(L")");
                                                            #line 3874 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                                    }
                                                                    increaseIndent(3);
                                                                    print(rightBrace());
                                                                    decreaseIndent();
                                                                    print(rightBrace());
                                                                    decreaseIndent(2);
                                                                  }
                                                            #line 6306 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 3883 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 6311 "PrintCLike.cpp"
  append(L"es = ");
                                                            #line 3884 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6315 "PrintCLike.cpp"
  append(L"e1");
                                                            #line 3885 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                if (useGlr)
                                                                {
                                                            #line 6322 "PrintCLike.cpp"
  append(L"\n");
  append(L"    pos = ");
                                                            #line 3890 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6327 "PrintCLike.cpp"
  append(L"b1");
                                                            #line 3891 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                else
                                                                {
                                                            #line 6334 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 3896 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6339 "PrintCLike.cpp"
  append(L"push(state, lookback");
                                                            #line 3897 "PrintCLike.cpp.template"
                                                                  if (tree)
                                                                  {
                                                            #line 6344 "PrintCLike.cpp"
  append(L", ");
                                                            #line 3899 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 6348 "PrintCLike.cpp"
  append(L"b1");
                                                            #line 3900 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 6352 "PrintCLike.cpp"
  append(L")");
                                                            #line 3901 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                            #line 6357 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 3904 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 6362 "PrintCLike.cpp"
  append(L"consume(");
                                                            #line 3905 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 6366 "PrintCLike.cpp"
  append(L"l1)");
                                                            #line 3906 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 6370 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3908 "PrintCLike.cpp.template"
                                                                printIndented(1, elseWithBraces());
                                                                if (useGlr)
                                                                {
                                                            #line 6377 "PrintCLike.cpp"
  append(L"\n");
  append(L"    pos = ");
                                                            #line 3912 "PrintCLike.cpp.template"
                                                                  if (tree)
                                                                  {
                                                                    print(thiz());
                                                            #line 6384 "PrintCLike.cpp"
  append(L"bs");
                                                            #line 3915 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6390 "PrintCLike.cpp"
  append(L"0");
                                                            #line 3918 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(semicolon());
                                                                }
                                                                else
                                                                {
                                                            #line 6398 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 3924 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6403 "PrintCLike.cpp"
  append(L"push(state, lookback");
                                                            #line 3925 "PrintCLike.cpp.template"
                                                                  if (tree)
                                                                  {
                                                            #line 6408 "PrintCLike.cpp"
  append(L", bs");
                                                            #line 3927 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 6412 "PrintCLike.cpp"
  append(L")");
                                                            #line 3928 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                increaseIndent();
                                                                print(rightBrace());
                                                                decreaseIndent();
                                                                if (! useGlr)
                                                                {
                                                            #line 6422 "PrintCLike.cpp"
  append(L"\n");
  append(L"  state = shift");
                                                            #line 3936 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                print(rightBrace());
                                                            #line 6429 "PrintCLike.cpp"
  append(L"\n");
  append(L"\n");
  append(L"if ");
                                                            #line 3941 "PrintCLike.cpp.template"
                                                                print(ifLeftParen());
                                                            #line 6435 "PrintCLike.cpp"
  append(L"reduce < 0");
                                                            #line 3942 "PrintCLike.cpp.template"
                                                                print(ifRightParen());
                                                                print(leftBrace());
                                                                if (trace)
                                                                {
                                                                  if (isCpp())
                                                                  {
                                                            #line 6444 "PrintCLike.cpp"
  append(L"\n");
  append(L"  fprintf(stderr, ");
                                                            #line 3949 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6451 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3953 "PrintCLike.cpp.template"
                                                                    print(writeTrace());
                                                                  }
                                                            #line 6457 "PrintCLike.cpp"
  append(L"\"\\\"/>");
                                                            #line 3955 "PrintCLike.cpp.template"
                                                                  if (! isHaxe())
                                                                  {
                                                            #line 6462 "PrintCLike.cpp"
  append(L"\\n\"");
                                                            #line 3957 "PrintCLike.cpp.template"
                                                                    print(endWriteTrace());
                                                                    print(semicolon());
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6470 "PrintCLike.cpp"
  append(L"\";\n");
  append(L"  trace(traceLine);");
                                                            #line 3963 "PrintCLike.cpp.template"
                                                                  }
                                                                }
                                                                if (useGlr)
                                                                {
                                                                  printStackAllocation();
                                                                }
                                                            #line 6480 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 3970 "PrintCLike.cpp.template"
                                                                if (useGlr) print(thiz());
                                                            #line 6485 "PrintCLike.cpp"
  append(L"action = ");
                                                            #line 3971 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 6489 "PrintCLike.cpp"
  append(L"predict(");
                                                            #line 3972 "PrintCLike.cpp.template"
                                                                if (useGlr) print(thiz());
                                                            #line 6493 "PrintCLike.cpp"
  append(L"state)");
                                                            #line 3973 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                if (useGlr)
                                                                {
                                                                  if (isCpp())
                                                                  {
                                                            #line 6501 "PrintCLike.cpp"
  append(L"\n");
  append(L"  break");
                                                            #line 3979 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6509 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return ");
                                                            #line 3984 "PrintCLike.cpp.template"
                                                                    if (isHaxe() || isTypescript() || isPython()) print(staticPrefix());
                                                            #line 6514 "PrintCLike.cpp"
  append(L"PARSING");
                                                            #line 3985 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                                }
                                                                else
                                                                {
                                                            #line 6522 "PrintCLike.cpp"
  append(L"\n");
  append(L"  nonterminalId = -1");
                                                            #line 3991 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                            #line 6528 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 3994 "PrintCLike.cpp.template"
                                                                print(elseWithBraces());
                                                                if (hasCustomCode)
                                                                {
                                                            #line 6534 "PrintCLike.cpp"
  append(L"\n");
  append(L"  nonterminalId = ");
                                                            #line 3998 "PrintCLike.cpp.template"
                                                                  print(staticPrefix());
                                                                  if (isGo())
                                                                  {
                                                            #line 6541 "PrintCLike.cpp"
  append(L"reduction");
                                                            #line 4001 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6547 "PrintCLike.cpp"
  append(L"REDUCTION");
                                                            #line 4004 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(leftbracket());
                                                            #line 6552 "PrintCLike.cpp"
  append(L"reduce");
                                                            #line 4006 "PrintCLike.cpp.template"
                                                                  print(rightbracket());
                                                                  print(semicolon());
                                                            #line 6557 "PrintCLike.cpp"
  append(L"\n");
  append(L"  reduce = ");
                                                            #line 4009 "PrintCLike.cpp.template"
                                                                  print(staticPrefix());
                                                                  if (isGo())
                                                                  {
                                                            #line 6564 "PrintCLike.cpp"
  append(L"reduction");
                                                            #line 4012 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6570 "PrintCLike.cpp"
  append(L"REDUCTION");
                                                            #line 4015 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(leftbracket());
                                                            #line 6575 "PrintCLike.cpp"
  append(L"reduce + 1");
                                                            #line 4017 "PrintCLike.cpp.template"
                                                                  print(rightbracket());
                                                                  print(semicolon());
                                                            #line 6580 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 4020 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                            #line 6585 "PrintCLike.cpp"
  append(L"reduce >= 0");
                                                            #line 4021 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  increaseIndent();
                                                                  print(leftBrace());
                                                                  if (useGlr)
                                                                  {
                                                            #line 6593 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 4027 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                                    print(thiz());
                                                                    if (isGo())
                                                                    {
                                                            #line 6601 "PrintCLike.cpp"
  append(L"IsUnambiguous");
                                                            #line 4031 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 6607 "PrintCLike.cpp"
  append(L"isUnambiguous");
                                                            #line 4034 "PrintCLike.cpp.template"
                                                                    }
                                                                    if (! isScala()) print(L"()");
                                                                    print(ifRightParen());
                                                                    print(leftBrace());
                                                            #line 6614 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4039 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                                    print(isGo() && useGlr ? L"E" : L"e");
                                                            #line 6620 "PrintCLike.cpp"
  append(L"xecute(reduce)");
                                                            #line 4041 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 6624 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4043 "PrintCLike.cpp.template"
                                                                    print(elseWithBraces());
                                                            #line 6629 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4045 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 6634 "PrintCLike.cpp"
  append(L"deferredCode = ");
                                                            #line 4046 "PrintCLike.cpp.template"
                                                                    if (isGo())
                                                                    {
                                                            #line 6639 "PrintCLike.cpp"
  append(L"&DeferredCode{");
                                                            #line 4048 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                                      if (! isPython())
                                                                      {
                                                            #line 6647 "PrintCLike.cpp"
  append(L"new ");
                                                            #line 4053 "PrintCLike.cpp.template"
                                                                      }
                                                                      if (! isHaxe() && ! isTypescript()) print(staticPrefix());
                                                            #line 6652 "PrintCLike.cpp"
  append(L"DeferredCode(");
                                                            #line 4055 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(thiz());
                                                            #line 6657 "PrintCLike.cpp"
  append(L"deferredCode, reduce, ");
                                                            #line 4057 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 6661 "PrintCLike.cpp"
  append(L"b0, ");
                                                            #line 4058 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 6665 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 4060 "PrintCLike.cpp.template"
                                                                    if (isGo())
                                                                    {
                                                            #line 6670 "PrintCLike.cpp"
  append(L"}");
                                                            #line 4063 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 6676 "PrintCLike.cpp"
  append(L")");
                                                            #line 4067 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(semicolon());
                                                                    increaseIndent();
                                                                    print(rightBrace());
                                                                    decreaseIndent();
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6687 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4076 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                                    print(isGo() && useGlr ? L"E" : L"e");
                                                            #line 6693 "PrintCLike.cpp"
  append(L"xecute(reduce)");
                                                            #line 4078 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                                  print(rightBrace());
                                                                  decreaseIndent();
                                                                }
                                                                else
                                                                {
                                                            #line 6703 "PrintCLike.cpp"
  append(L"\n");
  append(L"  nonterminalId = reduce");
                                                            #line 4086 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                if (resolvesAmbiguity)
                                                                {
                                                            #line 6711 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4091 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6716 "PrintCLike.cpp"
  append(L"eventCount");
                                                            #line 4092 "PrintCLike.cpp.template"
                                                                  print(incrementOp());
                                                                  print(semicolon());
                                                                }
                                                                if (trace)
                                                                {
                                                            #line 6724 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 4098 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                            #line 6729 "PrintCLike.cpp"
  append(L"shift >= 0");
                                                            #line 4099 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  printIndented(1, leftBrace());
                                                                  if (isCpp())
                                                                  {
                                                            #line 6736 "PrintCLike.cpp"
  append(L"\n");
  append(L"    fprintf(stderr, ");
                                                            #line 4104 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6743 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4108 "PrintCLike.cpp.template"
                                                                    print(writeTrace());
                                                                  }
                                                            #line 6749 "PrintCLike.cpp"
  append(L"\" \"");
                                                            #line 4110 "PrintCLike.cpp.template"
                                                                  print(endWriteTrace());
                                                                  print(semicolon());
                                                                  increaseIndent();
                                                                  print(rightBrace());
                                                                  decreaseIndent();
                                                                  if (isCpp())
                                                                  {
                                                            #line 6759 "PrintCLike.cpp"
  append(L"\n");
  append(L"  fprintf(stderr, \"reduce\\\" nonterminal=\\\"%s\\\" count=\\\"%d\\\"/>\\n\", ");
                                                            #line 4118 "PrintCLike.cpp.template"
                                                                    if (stringIntroducer()[0])
                                                                    {
                                                            #line 6765 "PrintCLike.cpp"
  append(L"Utf8Encoder::encode(");
                                                            #line 4120 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 6769 "PrintCLike.cpp"
  append(L"xmlEscape(");
                                                            #line 4121 "PrintCLike.cpp.template"
                                                                    print(nonterminalTableName());
                                                            #line 6773 "PrintCLike.cpp"
  append(L"[nonterminalId], 0).c_str()");
                                                            #line 4122 "PrintCLike.cpp.template"
                                                                    if (stringIntroducer()[0])
                                                                    {
                                                            #line 6778 "PrintCLike.cpp"
  append(L").c_str()");
                                                            #line 4124 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 6782 "PrintCLike.cpp"
  append(L", symbols);");
                                                            #line 4125 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6788 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4129 "PrintCLike.cpp.template"
                                                                    print(writeTrace());
                                                            #line 6793 "PrintCLike.cpp"
  append(L"\"reduce\\\" nonterminal=\\\"\" + ");
                                                            #line 4130 "PrintCLike.cpp.template"
                                                                    print(staticPrefix());
                                                            #line 6797 "PrintCLike.cpp"
  append(L"xmlEscape(");
                                                            #line 4131 "PrintCLike.cpp.template"
                                                                    print(staticPrefix());
                                                                    print(nonterminalTableName());
                                                                    print(leftbracket());
                                                            #line 6803 "PrintCLike.cpp"
  append(L"nonterminalId");
                                                            #line 4134 "PrintCLike.cpp.template"
                                                                    print(rightbracket());
                                                            #line 6807 "PrintCLike.cpp"
  append(L") + \"\\\" count=\\\"\" + ");
                                                            #line 4136 "PrintCLike.cpp.template"
                                                                    if (isPython())
                                                                    {
                                                            #line 6812 "PrintCLike.cpp"
  append(L"str(");
                                                            #line 4139 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (isGo())
                                                                    {
                                                            #line 6818 "PrintCLike.cpp"
  append(L"strconv.Itoa(");
                                                            #line 4143 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 6822 "PrintCLike.cpp"
  append(L"symbols");
                                                            #line 4145 "PrintCLike.cpp.template"
                                                                    if (isGo() || isPython())
                                                                    {
                                                            #line 6827 "PrintCLike.cpp"
  append(L")");
                                                            #line 4148 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 6831 "PrintCLike.cpp"
  append(L" + \"\\\"/>");
                                                            #line 4150 "PrintCLike.cpp.template"
                                                                    if (! isHaxe())
                                                                    {
                                                            #line 6836 "PrintCLike.cpp"
  append(L"\\n\"");
                                                            #line 4152 "PrintCLike.cpp.template"
                                                                      print(endWriteTrace());
                                                                      print(semicolon());
                                                                    }
                                                                    else
                                                                    {
                                                            #line 6844 "PrintCLike.cpp"
  append(L"\";\n");
  append(L"  trace(traceLine);");
                                                            #line 4158 "PrintCLike.cpp.template"
                                                                    }
                                                                  }
                                                                }
                                                                if (tree)
                                                                {
                                                            #line 6853 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 4164 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                                  print(thiz());
                                                            #line 6859 "PrintCLike.cpp"
  append(L"l1 == 0");
                                                            #line 4166 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  printIndented(1, leftBrace());
                                                            #line 6864 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4169 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6869 "PrintCLike.cpp"
  append(L"b1 = ");
                                                            #line 4170 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6873 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 4171 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  increaseIndent();
                                                                  print(rightBrace());
                                                                  decreaseIndent();
                                                            #line 6880 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 4176 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                            #line 6885 "PrintCLike.cpp"
  append(L"symbols > 0");
                                                            #line 4177 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  printIndented(1, leftBrace());
                                                                  if (useGlr)
                                                                  {
                                                                    printStackPop();
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6896 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4186 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 6901 "PrintCLike.cpp"
  append(L"top -= symbols * 3");
                                                            #line 4187 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 6905 "PrintCLike.cpp"
  append(L"\n");
  append(L"    state = ");
                                                            #line 4189 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 6910 "PrintCLike.cpp"
  append(L"iStack");
                                                            #line 4190 "PrintCLike.cpp.template"
                                                                    print(leftbracket());
                                                                    print(thiz());
                                                            #line 6915 "PrintCLike.cpp"
  append(L"top + 2");
                                                            #line 4192 "PrintCLike.cpp.template"
                                                                    print(rightbracket());
                                                                    print(semicolon());
                                                            #line 6920 "PrintCLike.cpp"
  append(L"\n");
  append(L"    bs = ");
                                                            #line 4195 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 6925 "PrintCLike.cpp"
  append(L"iStack");
                                                            #line 4196 "PrintCLike.cpp.template"
                                                                    print(leftbracket());
                                                                    print(thiz());
                                                            #line 6930 "PrintCLike.cpp"
  append(L"top + 1");
                                                            #line 4198 "PrintCLike.cpp.template"
                                                                    print(rightbracket());
                                                                    print(semicolon());
                                                                  }
                                                            #line 6936 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4202 "PrintCLike.cpp.template"
                                                                  printIndented(1, elseWithBraces());
                                                            #line 6941 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4204 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 6946 "PrintCLike.cpp"
  append(L"bs = ");
                                                            #line 4205 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6950 "PrintCLike.cpp"
  append(L"b1");
                                                            #line 4206 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 6954 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4208 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 6959 "PrintCLike.cpp"
  append(L"es = ");
                                                            #line 4209 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 6963 "PrintCLike.cpp"
  append(L"b1");
                                                            #line 4210 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  increaseIndent();
                                                                  print(rightBrace());
                                                                  decreaseIndent();
                                                            #line 6970 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 4215 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                            #line 6975 "PrintCLike.cpp"
  append(L"nonterminalId == ");
                                                            #line 4216 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 6979 "PrintCLike.cpp"
  append(L"target ");
                                                            #line 4217 "PrintCLike.cpp.template"
                                                                  if (isPython())
                                                                  {
                                                            #line 6984 "PrintCLike.cpp"
  append(L"and");
                                                            #line 4219 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 6990 "PrintCLike.cpp"
  append(L"&&");
                                                            #line 4222 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 6994 "PrintCLike.cpp"
  append(L" ");
                                                            #line 4223 "PrintCLike.cpp.template"
                                                                  if (useGlr)
                                                                  {
                                                                    print(thiz());
                                                            #line 7000 "PrintCLike.cpp"
  append(L"stack");
                                                            #line 4226 "PrintCLike.cpp.template"
                                                                    print(arrow());
                                                            #line 7004 "PrintCLike.cpp"
  append(L"link == ");
                                                            #line 4227 "PrintCLike.cpp.template"
                                                                    print(nullPtr());
                                                                  }
                                                                  else
                                                                  {
                                                            #line 7011 "PrintCLike.cpp"
  append(L"t == ");
                                                            #line 4231 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7015 "PrintCLike.cpp"
  append(L"top");
                                                            #line 4232 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(ifRightParen());
                                                                  printIndented(1, leftBrace());
                                                            #line 7021 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4236 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 7026 "PrintCLike.cpp"
  append(L"bs = ");
                                                            #line 4237 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 7030 "PrintCLike.cpp"
  append(L"bw");
                                                            #line 4238 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 7034 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4240 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 7039 "PrintCLike.cpp"
  append(L"es = ");
                                                            #line 4241 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 7043 "PrintCLike.cpp"
  append(L"b1");
                                                            #line 4242 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 7047 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4244 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 7052 "PrintCLike.cpp"
  append(L"bw = ");
                                                            #line 4245 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 7056 "PrintCLike.cpp"
  append(L"b1");
                                                            #line 4246 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  increaseIndent();
                                                                  print(rightBrace());
                                                                  decreaseIndent();
                                                            #line 7063 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 4251 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                                  if (useGlr) print(thiz());
                                                            #line 7069 "PrintCLike.cpp"
  append(L"eventHandler != ");
                                                            #line 4253 "PrintCLike.cpp.template"
                                                                  print(nullPtr());
                                                                  if (shiftAmbiguity)
                                                                  {
                                                                    print(isPython() ? L" or not " : L" || ! ");
                                                                    print(thiz());
                                                                    print(isGo() ? L"IsUnambiguous" : L"isUnambiguous");
                                                                    if (! isScala()) print(L"()");
                                                                  }
                                                                  print(ifRightParen());
                                                                  printIndented(1, leftBrace());
                                                                  if (useGlr)
                                                                  {
                                                            #line 7084 "PrintCLike.cpp"
  append(L"\n");
  append(L"    if ");
                                                            #line 4266 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                                    print(thiz());
                                                                    if (isGo())
                                                                    {
                                                            #line 7092 "PrintCLike.cpp"
  append(L"IsUnambiguous");
                                                            #line 4270 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 7098 "PrintCLike.cpp"
  append(L"isUnambiguous");
                                                            #line 4273 "PrintCLike.cpp.template"
                                                                    }
                                                                    if (! isScala()) print(L"()");
                                                                    print(ifRightParen());
                                                                    printIndented(2, leftBrace());
                                                                    increaseIndent();
                                                                  }
                                                            #line 7107 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4280 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 7112 "PrintCLike.cpp"
  append(L"eventHandler");
                                                            #line 4281 "PrintCLike.cpp.template"
                                                                  if (shiftAmbiguity && isTypescript()) print(L"!");
                                                                  print(arrow());
                                                                  if (isGo())
                                                                  {
                                                            #line 7119 "PrintCLike.cpp"
  append(L"N");
                                                            #line 4285 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 7125 "PrintCLike.cpp"
  append(L"n");
                                                            #line 4288 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 7129 "PrintCLike.cpp"
  append(L"onterminal(nonterminalId, ");
                                                            #line 4289 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 7133 "PrintCLike.cpp"
  append(L"bs, ");
                                                            #line 4290 "PrintCLike.cpp.template"
                                                                  if (useGlr) print(thiz());
                                                            #line 7137 "PrintCLike.cpp"
  append(L"es, symbols)");
                                                            #line 4291 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  if (useGlr)
                                                                  {
                                                                    decreaseIndent();
                                                            #line 7144 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4296 "PrintCLike.cpp.template"
                                                                    printIndented(2, elseWithBraces());
                                                            #line 7149 "PrintCLike.cpp"
  append(L"\n");
  append(L"      ");
                                                            #line 4298 "PrintCLike.cpp.template"
                                                                    if (useGlr) print(thiz());
                                                            #line 7154 "PrintCLike.cpp"
  append(L"deferredEvent = ");
                                                            #line 4299 "PrintCLike.cpp.template"
                                                                    if (isGo())
                                                                    {
                                                            #line 7159 "PrintCLike.cpp"
  append(L"&NonterminalEvent{&AbstractDeferredEvent{this.deferredEvent, nonterminalId, this.bs, this.es}, symbols}");
                                                            #line 4302 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                                      if (! isPython())
                                                                      {
                                                            #line 7167 "PrintCLike.cpp"
  append(L"new ");
                                                            #line 4307 "PrintCLike.cpp.template"
                                                                      }
                                                                      if (! isHaxe() && ! isTypescript()) print(staticPrefix());
                                                                      if (isJavascript() || isTypescript())
                                                                      {
                                                            #line 7174 "PrintCLike.cpp"
  append(L"DeferredEvent");
                                                            #line 4311 "PrintCLike.cpp.template"
                                                                      }
                                                                      else
                                                                      {
                                                            #line 7180 "PrintCLike.cpp"
  append(L"NonterminalEvent");
                                                            #line 4314 "PrintCLike.cpp.template"
                                                                      }
                                                            #line 7184 "PrintCLike.cpp"
  append(L"(");
                                                            #line 4315 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 7188 "PrintCLike.cpp"
  append(L"deferredEvent, nonterminalId, ");
                                                            #line 4316 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 7192 "PrintCLike.cpp"
  append(L"bs, ");
                                                            #line 4317 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 7196 "PrintCLike.cpp"
  append(L"es, symbols)");
                                                            #line 4319 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                                    }
                                                                    increaseIndent(2);
                                                                    print(rightBrace());
                                                                    decreaseIndent(2);
                                                                  }
                                                                  increaseIndent();
                                                                  print(rightBrace());
                                                                  decreaseIndent();
                                                                }
                                                                else
                                                                {
                                                            #line 7211 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 4332 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                            #line 7216 "PrintCLike.cpp"
  append(L"symbols > 0");
                                                            #line 4333 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  printIndented(1, leftBrace());
                                                                  if (useGlr)
                                                                  {
                                                                    printStackPop();
                                                                  }
                                                                  else
                                                                  {
                                                            #line 7227 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4342 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7232 "PrintCLike.cpp"
  append(L"top -= symbols << 1;\n");
  append(L"    state = ");
                                                            #line 4344 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7237 "PrintCLike.cpp"
  append(L"iStack");
                                                            #line 4345 "PrintCLike.cpp.template"
                                                                    print(leftbracket());
                                                                    print(thiz());
                                                            #line 7242 "PrintCLike.cpp"
  append(L"top + 1");
                                                            #line 4347 "PrintCLike.cpp.template"
                                                                    print(rightbracket());
                                                                    print(semicolon());
                                                                  }
                                                                  increaseIndent();
                                                                  print(rightBrace());
                                                                  decreaseIndent();
                                                                  if (useGlr && tree)
                                                                  {
                                                            #line 7253 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 4356 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                            #line 7258 "PrintCLike.cpp"
  append(L"nonterminalId == ");
                                                            #line 4357 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7262 "PrintCLike.cpp"
  append(L"target ");
                                                            #line 4358 "PrintCLike.cpp.template"
                                                                    if (isPython())
                                                                    {
                                                            #line 7267 "PrintCLike.cpp"
  append(L"and");
                                                            #line 4360 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 7273 "PrintCLike.cpp"
  append(L"&&");
                                                            #line 4363 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 7277 "PrintCLike.cpp"
  append(L" ");
                                                            #line 4364 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7281 "PrintCLike.cpp"
  append(L"stack");
                                                            #line 4365 "PrintCLike.cpp.template"
                                                                    print(arrow());
                                                            #line 7285 "PrintCLike.cpp"
  append(L"link == ");
                                                            #line 4366 "PrintCLike.cpp.template"
                                                                    print(nullPtr());
                                                                    print(ifRightParen());
                                                                    printIndented(1, leftBrace());
                                                            #line 7291 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4370 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7296 "PrintCLike.cpp"
  append(L"bs = ");
                                                            #line 4371 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7300 "PrintCLike.cpp"
  append(L"bw");
                                                            #line 4372 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 7304 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 4374 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7309 "PrintCLike.cpp"
  append(L"bw = ");
                                                            #line 4375 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7313 "PrintCLike.cpp"
  append(L"b1");
                                                            #line 4376 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                    increaseIndent();
                                                                    print(rightBrace());
                                                                    decreaseIndent();
                                                                  }
                                                                }
                                                            #line 7322 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4383 "PrintCLike.cpp.template"
                                                                if (useGlr) print(thiz());
                                                            #line 7327 "PrintCLike.cpp"
  append(L"action = ");
                                                            #line 4384 "PrintCLike.cpp.template"
                                                                print(staticPrefix());
                                                                print(isGo() ? L"reduceAction" : L"goTo");
                                                            #line 7332 "PrintCLike.cpp"
  append(L"(nonterminalId, ");
                                                            #line 4386 "PrintCLike.cpp.template"
                                                                if (useGlr) print(thiz());
                                                            #line 7336 "PrintCLike.cpp"
  append(L"state)");
                                                            #line 4387 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                print(rightBrace());
                                                                decreaseIndent();
                                                                print(rightBrace());
                                                                decreaseIndent();
                                                                if (useGlr)
                                                                {
                                                                  if (isScala())
                                                                  {
                                                            #line 7348 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ERROR");
                                                            #line 4397 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isCpp())
                                                                  {
                                                            #line 7355 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return PARSING;");
                                                            #line 4401 "PrintCLike.cpp.template"
                                                                  }
                                                                }
                                                                print(rightBrace());
                                                                if (isJavascript() && useGlr)
                                                                {
                                                            #line 7364 "PrintCLike.cpp"
  append(L";");
                                                            #line 4406 "PrintCLike.cpp.template"
                                                                }
                                                            #line 7368 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4408 "PrintCLike.cpp.template"
                                                                if ((tree || hasCustomCode) && useGlr)
                                                                {
                                                                  openMethod(boolType(), L"", L"isUnambiguous", L"", false, L"ParsingThread");
                                                                  print(leftBrace());
                                                            #line 7375 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return ");
                                                            #line 4413 "PrintCLike.cpp.template"
                                                                  if (isPython())
                                                                  {
                                                            #line 7381 "PrintCLike.cpp"
  append(L"len(self.threads) == 0");
                                                            #line 4415 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                                    print(thiz());
                                                            #line 7388 "PrintCLike.cpp"
  append(L"threads");
                                                            #line 4419 "PrintCLike.cpp.template"
                                                                    print(arrow());
                                                                    if (isCpp())
                                                                    {
                                                            #line 7394 "PrintCLike.cpp"
  append(L"empty();");
                                                            #line 4422 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 7400 "PrintCLike.cpp"
  append(L"isEmpty");
                                                            #line 4425 "PrintCLike.cpp.template"
                                                                      if (! isScala()) print(L"()");
                                                                      print(semicolon());
                                                                    }
                                                                  }
                                                                  print(rightBrace());
                                                            #line 7408 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4431 "PrintCLike.cpp.template"
                                                                }
                                                                if (hasCustomCode)
                                                                {
                                                                  if (useGlr)
                                                                  {
                                                                    if (isJavascript())
                                                                    {
                                                            #line 7418 "PrintCLike.cpp"
  append(L"\n");
  append(L"this.executeDeferredCode = function()\n");
                                                            #line 4440 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (isTypescript())
                                                                    {
                                                            #line 7425 "PrintCLike.cpp"
  append(L"\n");
  append(L"executeDeferredCode()\n");
                                                            #line 4445 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                                      openMethod(voidType(), L"", L"executeDeferredCode", L"", false, L"ParsingThread");
                                                                    }
                                                                    print(leftBrace());
                                                                    increaseIndent();
                                                            #line 7436 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 4453 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                                    print(thiz());
                                                            #line 7442 "PrintCLike.cpp"
  append(L"deferredCode != ");
                                                            #line 4455 "PrintCLike.cpp.template"
                                                                    print(nullPtr());
                                                                    print(ifRightParen());
                                                                    print(leftBrace());
                                                                    increaseIndent();
                                                            #line 7449 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4460 "PrintCLike.cpp.template"
                                                                    if (isJavascript() || isHaxe() || isScala() || isTypescript())
                                                                    {
                                                            #line 7454 "PrintCLike.cpp"
  append(L"var ");
                                                            #line 4462 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (! isGo() && ! isPython())
                                                                    {
                                                            #line 7460 "PrintCLike.cpp"
  append(L"DeferredCode ");
                                                            #line 4465 "PrintCLike.cpp.template"
                                                                    }
                                                                    if (isCpp()) print(L"*");
                                                            #line 7465 "PrintCLike.cpp"
  append(L"predecessor");
                                                            #line 4467 "PrintCLike.cpp.template"
                                                                    print(assign());
                                                                    print(thiz());
                                                            #line 7470 "PrintCLike.cpp"
  append(L"deferredCode");
                                                            #line 4469 "PrintCLike.cpp.template"
                                                                    print(arrow());
                                                            #line 7474 "PrintCLike.cpp"
  append(L"link");
                                                            #line 4470 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 7478 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4472 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7482 "PrintCLike.cpp"
  append(L"deferredCode");
                                                            #line 4473 "PrintCLike.cpp.template"
                                                                    print(arrow());
                                                            #line 7486 "PrintCLike.cpp"
  append(L"link = ");
                                                            #line 4474 "PrintCLike.cpp.template"
                                                                    print(nullPtr());
                                                                    print(semicolon());
                                                                    if (isGo())
                                                                    {
                                                            #line 7493 "PrintCLike.cpp"
  append(L"\n");
  append(L"for ");
                                                            #line 4479 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 7500 "PrintCLike.cpp"
  append(L"\n");
  append(L"while ");
                                                            #line 4483 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(ifLeftParen());
                                                            #line 7506 "PrintCLike.cpp"
  append(L"predecessor != ");
                                                            #line 4485 "PrintCLike.cpp.template"
                                                                    print(nullPtr());
                                                                    print(ifRightParen());
                                                                    print(leftBrace());
                                                            #line 7512 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4489 "PrintCLike.cpp.template"
                                                                    if (isJavascript() || isHaxe() || isScala() || isTypescript())
                                                                    {
                                                            #line 7518 "PrintCLike.cpp"
  append(L"var ");
                                                            #line 4491 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (! isGo() && ! isPython())
                                                                    {
                                                            #line 7524 "PrintCLike.cpp"
  append(L"DeferredCode ");
                                                            #line 4494 "PrintCLike.cpp.template"
                                                                    }
                                                                    if (isCpp()) print(L"*");
                                                            #line 7529 "PrintCLike.cpp"
  append(L"nextCode");
                                                            #line 4496 "PrintCLike.cpp.template"
                                                                    print(assign());
                                                            #line 7533 "PrintCLike.cpp"
  append(L"predecessor");
                                                            #line 4497 "PrintCLike.cpp.template"
                                                                    print(arrow());
                                                            #line 7537 "PrintCLike.cpp"
  append(L"link");
                                                            #line 4498 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 7541 "PrintCLike.cpp"
  append(L"\n");
  append(L"  predecessor");
                                                            #line 4500 "PrintCLike.cpp.template"
                                                                    print(arrow());
                                                            #line 7546 "PrintCLike.cpp"
  append(L"link = ");
                                                            #line 4501 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7550 "PrintCLike.cpp"
  append(L"deferredCode");
                                                            #line 4502 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 7554 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4504 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7559 "PrintCLike.cpp"
  append(L"deferredCode = predecessor");
                                                            #line 4505 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 7563 "PrintCLike.cpp"
  append(L"\n");
  append(L"  predecessor = nextCode");
                                                            #line 4507 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                    print(rightBrace());
                                                            #line 7569 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4510 "PrintCLike.cpp.template"
                                                                    print(intVar());
                                                            #line 7573 "PrintCLike.cpp"
  append(L"b0t");
                                                            #line 4511 "PrintCLike.cpp.template"
                                                                    print(assign());
                                                                    print(thiz());
                                                            #line 7578 "PrintCLike.cpp"
  append(L"b0");
                                                            #line 4513 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 7582 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4515 "PrintCLike.cpp.template"
                                                                    print(intVar());
                                                            #line 7586 "PrintCLike.cpp"
  append(L"e0t");
                                                            #line 4516 "PrintCLike.cpp.template"
                                                                    print(assign());
                                                                    print(thiz());
                                                            #line 7591 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 4518 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                    if (isGo())
                                                                    {
                                                            #line 7597 "PrintCLike.cpp"
  append(L"\n");
  append(L"for ");
                                                            #line 4522 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 7604 "PrintCLike.cpp"
  append(L"\n");
  append(L"while ");
                                                            #line 4526 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(ifLeftParen());
                                                                    print(thiz());
                                                            #line 7611 "PrintCLike.cpp"
  append(L"deferredCode != ");
                                                            #line 4529 "PrintCLike.cpp.template"
                                                                    print(nullPtr());
                                                                    print(ifRightParen());
                                                                    print(leftBrace());
                                                            #line 7617 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4533 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7622 "PrintCLike.cpp"
  append(L"b0 = ");
                                                            #line 4534 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7626 "PrintCLike.cpp"
  append(L"deferredCode");
                                                            #line 4535 "PrintCLike.cpp.template"
                                                                    print(arrow());
                                                            #line 7630 "PrintCLike.cpp"
  append(L"b0");
                                                            #line 4536 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 7634 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4538 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7639 "PrintCLike.cpp"
  append(L"e0 = ");
                                                            #line 4539 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7643 "PrintCLike.cpp"
  append(L"deferredCode");
                                                            #line 4540 "PrintCLike.cpp.template"
                                                                    print(arrow());
                                                            #line 7647 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 4541 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 7651 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4543 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                                    print(isGo() ? L"E" : L"e");
                                                            #line 7657 "PrintCLike.cpp"
  append(L"xecute(");
                                                            #line 4545 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7661 "PrintCLike.cpp"
  append(L"deferredCode");
                                                            #line 4546 "PrintCLike.cpp.template"
                                                                    print(arrow());
                                                            #line 7665 "PrintCLike.cpp"
  append(L"codeId)");
                                                            #line 4547 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                    if (isCpp())
                                                                    {
                                                            #line 7671 "PrintCLike.cpp"
  append(L"\n");
  append(L"  DeferredCode *next = deferredCode->link;\n");
  append(L"  delete deferredCode;\n");
  append(L"  deferredCode = next;");
                                                            #line 4553 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 7680 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4557 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 7685 "PrintCLike.cpp"
  append(L"deferredCode = ");
                                                            #line 4558 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 7689 "PrintCLike.cpp"
  append(L"deferredCode");
                                                            #line 4559 "PrintCLike.cpp.template"
                                                                      print(arrow());
                                                            #line 7693 "PrintCLike.cpp"
  append(L"link");
                                                            #line 4560 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                                    }
                                                                    print(rightBrace());
                                                            #line 7699 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4564 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7703 "PrintCLike.cpp"
  append(L"b0 = b0t");
                                                            #line 4565 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 7707 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4567 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7711 "PrintCLike.cpp"
  append(L"e0 = e0t");
                                                            #line 4568 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                    decreaseIndent();
                                                                    print(rightBrace());
                                                                    decreaseIndent();
                                                                    print(rightBrace());
                                                            #line 7719 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4574 "PrintCLike.cpp.template"
                                                                  }
                                                                  openMethod(voidType(), L"", L"execute", L"int reduce", false, useGlr ? L"ParsingThread" : className.c_str());
                                                                  print(leftBrace());
                                                                  increaseIndent();
                                                                  if (! isPython())
                                                                  {
                                                            #line 7728 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4581 "PrintCLike.cpp.template"
                                                                    if (! isScala())
                                                                    {
                                                            #line 7733 "PrintCLike.cpp"
  append(L"switch ");
                                                            #line 4583 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(ifLeftParen());
                                                            #line 7738 "PrintCLike.cpp"
  append(L"reduce");
                                                            #line 4585 "PrintCLike.cpp.template"
                                                                    print(ifRightParen());
                                                                    if (isScala())
                                                                    {
                                                            #line 7744 "PrintCLike.cpp"
  append(L" match");
                                                            #line 4588 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(leftBrace());
                                                                  }
                                                                  int lastContentId = grammar->distinctCodeAnnotations.size() - 1;
                                                                  for (int contentId = 0; contentId <= lastContentId; ++contentId)
                                                                  {
                                                                    ProcessingInstruction *p = grammar->distinctCodeAnnotations[contentId];
                                                                    if (! isPython())
                                                                    {
                                                            #line 7756 "PrintCLike.cpp"
  append(L"\n");
  append(L"case ");
                                                            #line 4598 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (contentId == 0)
                                                                    {
                                                            #line 7763 "PrintCLike.cpp"
  append(L"\n");
  append(L"if reduce == ");
                                                            #line 4602 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 7770 "PrintCLike.cpp"
  append(L"\n");
  append(L"elif reduce == ");
                                                            #line 4606 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(format.toString<wchar_t>(contentId));
                                                                    print(caseIntroducer());
                                                                    increaseIndent();
                                                                    print(leftBrace());
                                                                    visitProcessingInstruction(p);
                                                                    print(rightBrace());
                                                                    if (! isScala() && ! isHaxe() && ! isGo() && ! isPython())
                                                                    {
                                                            #line 7783 "PrintCLike.cpp"
  append(L"\n");
  append(L"break");
                                                            #line 4616 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                                    }
                                                                    decreaseIndent();
                                                                  }
                                                                  if (isScala())
                                                                  {
                                                            #line 7793 "PrintCLike.cpp"
  append(L"\n");
  append(L"case _");
                                                            #line 4623 "PrintCLike.cpp.template"
                                                                    print(caseIntroducer());
                                                                  }
                                                                  else if (! isPython())
                                                                  {
                                                            #line 7801 "PrintCLike.cpp"
  append(L"\n");
  append(L"default");
                                                            #line 4628 "PrintCLike.cpp.template"
                                                                    print(caseIntroducer());
                                                                  }
                                                                  if (! isScala() && ! isHaxe() && ! isGo() && ! isPython())
                                                                  {
                                                            #line 7809 "PrintCLike.cpp"
  append(L"\n");
  append(L"  break");
                                                            #line 4633 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                                  print(rightBrace());
                                                                  decreaseIndent();
                                                                  print(rightBrace());
                                                            #line 7818 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4639 "PrintCLike.cpp.template"
                                                                }
                                                                if (! isGo())
                                                                  decreaseIndent();
                                                              }

                                                              if (useGlr)
                                                              {
                                                                beginPublic();
                                                                printInitializer();
                                                                if (! isCpp())
                                                                  beginNonpublic();
                                                              }

                                                              WString name;
                                                              for (int i = 0; i < consumeMethods; ++i)
                                                              {
                                                                if (! isGo())
                                                                  increaseIndent();
                                                                name = L"consume";
                                                                if (i == 1) name += L"T";
                                                                openMethod(voidType(), L"", name.c_str(), L"int t", false, useGlr ? L"ParsingThread" : className.c_str());
                                                                print(leftBrace());
                                                                increaseIndent();
                                                            #line 7844 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 4663 "PrintCLike.cpp.template"
                                                                print(ifLeftParen());
                                                                print(thiz());
                                                            #line 7850 "PrintCLike.cpp"
  append(L"l1 == t");
                                                            #line 4665 "PrintCLike.cpp.template"
                                                                print(ifRightParen());
                                                                print(leftBrace());
                                                                increaseIndent();
                                                                if (tree && i == 0 && ! isLrParser)
                                                                {
                                                                  if (anyWhitespace && ! isLrParser)
                                                                  {
                                                            #line 7860 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4673 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 7864 "PrintCLike.cpp"
  append(L"whitespace");
                                                            #line 4674 "PrintCLike.cpp.template"
                                                                    print(isScala() ? L"" : L"()");
                                                                    print(semicolon());
                                                                  }
                                                            #line 7870 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4678 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 7874 "PrintCLike.cpp"
  append(L"eventHandler");
                                                            #line 4679 "PrintCLike.cpp.template"
                                                                  if (shiftAmbiguity && isTypescript()) print(L"!");
                                                                  print(arrow());
                                                                  if (isGo())
                                                                  {
                                                            #line 7881 "PrintCLike.cpp"
  append(L"T");
                                                            #line 4683 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 7887 "PrintCLike.cpp"
  append(L"t");
                                                            #line 4686 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 7891 "PrintCLike.cpp"
  append(L"erminal(");
                                                            #line 4687 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 7895 "PrintCLike.cpp"
  append(L"l1, ");
                                                            #line 4688 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 7899 "PrintCLike.cpp"
  append(L"b1, ");
                                                            #line 4689 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 7903 "PrintCLike.cpp"
  append(L"e1)");
                                                            #line 4690 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                            #line 7908 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4693 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 7912 "PrintCLike.cpp"
  append(L"b0 = ");
                                                            #line 4694 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 7916 "PrintCLike.cpp"
  append(L"b1; ");
                                                            #line 4695 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 7920 "PrintCLike.cpp"
  append(L"e0 = ");
                                                            #line 4696 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 7924 "PrintCLike.cpp"
  append(L"e1;");
                                                            #line 4697 "PrintCLike.cpp.template"
                                                                for (size_t k = 1; k < grammar->k; ++k)
                                                                {
                                                            #line 7929 "PrintCLike.cpp"
  append(L" ");
                                                            #line 4699 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 7933 "PrintCLike.cpp"
  append(L"l");
                                                            #line 4700 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(k));
                                                            #line 7937 "PrintCLike.cpp"
  append(L" = ");
                                                            #line 4701 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 7941 "PrintCLike.cpp"
  append(L"l");
                                                            #line 4702 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(k + 1));
                                                                  print(isPython() ? L"\n" : L"; ");
                                                            #line 7946 "PrintCLike.cpp"
  append(L"if ");
                                                            #line 4704 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                                  print(thiz());
                                                            #line 7951 "PrintCLike.cpp"
  append(L"l");
                                                            #line 4706 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(k));
                                                            #line 7955 "PrintCLike.cpp"
  append(L" != 0");
                                                            #line 4707 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  if (isPython())
                                                                  {
                                                                    increaseIndent();
                                                                  }
                                                                  else
                                                                  {
                                                            #line 7965 "PrintCLike.cpp"
  append(L" {");
                                                            #line 4714 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 7969 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4716 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 7973 "PrintCLike.cpp"
  append(L"b");
                                                            #line 4717 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(k));
                                                            #line 7977 "PrintCLike.cpp"
  append(L" = ");
                                                            #line 4718 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 7981 "PrintCLike.cpp"
  append(L"b");
                                                            #line 4719 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(k + 1));
                                                            #line 7985 "PrintCLike.cpp"
  append(L"; ");
                                                            #line 4720 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 7989 "PrintCLike.cpp"
  append(L"e");
                                                            #line 4721 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(k));
                                                            #line 7993 "PrintCLike.cpp"
  append(L" = ");
                                                            #line 4722 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 7997 "PrintCLike.cpp"
  append(L"e");
                                                            #line 4723 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(k + 1));
                                                            #line 8001 "PrintCLike.cpp"
  append(L";");
                                                            #line 4724 "PrintCLike.cpp.template"
                                                                }
                                                            #line 8005 "PrintCLike.cpp"
  append(L" ");
                                                            #line 4725 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 8009 "PrintCLike.cpp"
  append(L"l");
                                                            #line 4726 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(grammar->k));
                                                            #line 8013 "PrintCLike.cpp"
  append(L" = 0");
                                                            #line 4727 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                if (grammar->k > 1)
                                                                {
                                                            #line 8019 "PrintCLike.cpp"
  append(L" ");
                                                            #line 4730 "PrintCLike.cpp.template"
                                                                  for (size_t k = 1; k < grammar->k; ++k)
                                                                  {
                                                                    if (! isPython())
                                                                    {
                                                            #line 8026 "PrintCLike.cpp"
  append(L"}");
                                                            #line 4734 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                                      decreaseIndent();
                                                                    }
                                                                  }
                                                                }
                                                                decreaseIndent();
                                                                if (trace && ! isLrParser)
                                                                {
                                                                  if (isCpp())
                                                                  {
                                                            #line 8041 "PrintCLike.cpp"
  append(L"\n");
  append(L"  fprintf(stderr, \"  <parse terminal=\\\"%s\\\"%s%s%s/>\\n\", ");
                                                            #line 4747 "PrintCLike.cpp.template"
                                                                    if (stringIntroducer()[0])
                                                                    {
                                                            #line 8047 "PrintCLike.cpp"
  append(L"Utf8Encoder::encode(");
                                                            #line 4750 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 8051 "PrintCLike.cpp"
  append(L"xmlEscape(TOKEN[t], 0).c_str()");
                                                            #line 4752 "PrintCLike.cpp.template"
                                                                    if (stringIntroducer()[0])
                                                                    {
                                                            #line 8056 "PrintCLike.cpp"
  append(L").c_str()");
                                                            #line 4754 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 8060 "PrintCLike.cpp"
  append(L", (l1 == 0 ? \"\" : \" input=\\\"\"),  (l1 == 0 ? \"\" : ");
                                                            #line 4756 "PrintCLike.cpp.template"
                                                                    if (stringIntroducer()[0])
                                                                    {
                                                            #line 8065 "PrintCLike.cpp"
  append(L"Utf8Encoder::encode(");
                                                            #line 4759 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 8069 "PrintCLike.cpp"
  append(L"xmlEscape(lookaheadString().c_str(), 0).c_str()");
                                                            #line 4761 "PrintCLike.cpp.template"
                                                                    if (stringIntroducer()[0])
                                                                    {
                                                            #line 8074 "PrintCLike.cpp"
  append(L").c_str()");
                                                            #line 4763 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 8078 "PrintCLike.cpp"
  append(L"), (l1 == 0 ? \"\" : \"\\\"\"));");
                                                            #line 4765 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                                    if (isGo())
                                                                    {
                                                            #line 8086 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var inputAttr string\n");
  append(L"  if (this.l1 == 0) {\n");
  append(L"    inputAttr = \"\"\n");
  append(L"  } else {\n");
  append(L"    inputAttr = \" input=\\\"\" + xmlEscape(this.lookaheadString()) + \"\\\"\"\n");
  append(L"  }");
                                                            #line 4776 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 8096 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4778 "PrintCLike.cpp.template"
                                                                    if (isHaxe())
                                                                    {
                                                            #line 8102 "PrintCLike.cpp"
  append(L"trace(");
                                                            #line 4780 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                                      print(writeTrace());
                                                                    }
                                                            #line 8110 "PrintCLike.cpp"
  append(L"\"  <parse terminal=\\\"\" + ");
                                                            #line 4785 "PrintCLike.cpp.template"
                                                                    print(staticPrefix());
                                                            #line 8114 "PrintCLike.cpp"
  append(L"xmlEscape(");
                                                            #line 4786 "PrintCLike.cpp.template"
                                                                    print(staticPrefix());
                                                                    print(tokenTableName());
                                                                    print(leftbracket());
                                                            #line 8120 "PrintCLike.cpp"
  append(L"t");
                                                            #line 4789 "PrintCLike.cpp.template"
                                                                    print(rightbracket());
                                                            #line 8124 "PrintCLike.cpp"
  append(L") + \"\\\"\" + ");
                                                            #line 4790 "PrintCLike.cpp.template"
                                                                    if (isGo())
                                                                    {
                                                            #line 8129 "PrintCLike.cpp"
  append(L"inputAttr");
                                                            #line 4792 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 8135 "PrintCLike.cpp"
  append(L"(");
                                                            #line 4795 "PrintCLike.cpp.template"
                                                                      if (isScala())
                                                                      {
                                                            #line 8140 "PrintCLike.cpp"
  append(L"if (l1 == 0) \"\" else");
                                                            #line 4797 "PrintCLike.cpp.template"
                                                                      }
                                                                      else if (isPython())
                                                                      {
                                                            #line 8146 "PrintCLike.cpp"
  append(L"\"\" if self.l1 == 0 else");
                                                            #line 4800 "PrintCLike.cpp.template"
                                                                      }
                                                                      else
                                                                      {
                                                                        print(thiz());
                                                            #line 8153 "PrintCLike.cpp"
  append(L"l1 == 0 ? \"\" :");
                                                            #line 4804 "PrintCLike.cpp.template"
                                                                      }
                                                            #line 8157 "PrintCLike.cpp"
  append(L" \" input=\\\"\" + ");
                                                            #line 4805 "PrintCLike.cpp.template"
                                                                      print(staticPrefix());
                                                            #line 8161 "PrintCLike.cpp"
  append(L"xmlEscape(");
                                                            #line 4806 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 8165 "PrintCLike.cpp"
  append(L"lookaheadString");
                                                            #line 4807 "PrintCLike.cpp.template"
                                                                      if (! isScala()) print(L"()");
                                                            #line 8169 "PrintCLike.cpp"
  append(L") + \"\\\"\")");
                                                            #line 4808 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 8173 "PrintCLike.cpp"
  append(L" + \"/>");
                                                            #line 4809 "PrintCLike.cpp.template"
                                                                    if (isHaxe())
                                                                    {
                                                            #line 8178 "PrintCLike.cpp"
  append(L"\")");
                                                            #line 4811 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 8184 "PrintCLike.cpp"
  append(L"\\n\"");
                                                            #line 4814 "PrintCLike.cpp.template"
                                                                      print(endWriteTrace());
                                                                    }
                                                                    print(semicolon());
                                                                  }
                                                                }
                                                                print(rightBrace());
                                                                if (hasBacktracking)
                                                                {
                                                                  if (grammar->noThrow)
                                                                  {
                                                                    print(isGo() ? L" " : L"\n");
                                                            #line 8198 "PrintCLike.cpp"
  append(L"el");
                                                            #line 4825 "PrintCLike.cpp.template"
                                                                    if (! isPython())
                                                                    {
                                                            #line 8203 "PrintCLike.cpp"
  append(L"se ");
                                                            #line 4827 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 8207 "PrintCLike.cpp"
  append(L"if ");
                                                            #line 4828 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                                    print(thiz());
                                                                    print(token());
                                                            #line 8213 "PrintCLike.cpp"
  append(L" < 0");
                                                            #line 4831 "PrintCLike.cpp.template"
                                                                    print(ifRightParen());
                                                                    print(leftBrace());
                                                            #line 8218 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4834 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8223 "PrintCLike.cpp"
  append(L"error(");
                                                            #line 4835 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8227 "PrintCLike.cpp"
  append(L"b1, ");
                                                            #line 4836 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8231 "PrintCLike.cpp"
  append(L"e1, -");
                                                            #line 4837 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8235 "PrintCLike.cpp"
  append(L"l1, 0, 0)");
                                                            #line 4838 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                    if (i == 0)
                                                                    {
                                                            #line 8241 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4842 "PrintCLike.cpp.template"
                                                                      print(beginThrowStmt());
                                                                      print(thiz());
                                                            #line 8247 "PrintCLike.cpp"
  append(L"bx, ");
                                                            #line 4844 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 8251 "PrintCLike.cpp"
  append(L"ex, ");
                                                            #line 4845 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 8255 "PrintCLike.cpp"
  append(L"sx, ");
                                                            #line 4846 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 8259 "PrintCLike.cpp"
  append(L"lx, ");
                                                            #line 4847 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 8263 "PrintCLike.cpp"
  append(L"tx");
                                                            #line 4848 "PrintCLike.cpp.template"
                                                                      print(endThrowStmt());
                                                                      print(semicolon());
                                                                    }
                                                                    print(rightBrace());
                                                                  }
                                                                  print(isGo() ? L" " : L"\n");
                                                            #line 8272 "PrintCLike.cpp"
  append(L"else");
                                                            #line 4854 "PrintCLike.cpp.template"
                                                                  if (isPython()) print(L":");
                                                                  print(leftBrace());
                                                            #line 8277 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4857 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8282 "PrintCLike.cpp"
  append(L"error(");
                                                            #line 4858 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8286 "PrintCLike.cpp"
  append(L"b1, ");
                                                            #line 4859 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8290 "PrintCLike.cpp"
  append(L"e1, 0, ");
                                                            #line 4860 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8294 "PrintCLike.cpp"
  append(L"l1, t)");
                                                            #line 4861 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  if (i == 0 && grammar->noThrow)
                                                                  {
                                                            #line 8300 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4865 "PrintCLike.cpp.template"
                                                                    print(beginThrowStmt());
                                                                    print(thiz());
                                                            #line 8306 "PrintCLike.cpp"
  append(L"bx, ");
                                                            #line 4867 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8310 "PrintCLike.cpp"
  append(L"ex, ");
                                                            #line 4868 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8314 "PrintCLike.cpp"
  append(L"sx, ");
                                                            #line 4869 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8318 "PrintCLike.cpp"
  append(L"lx, ");
                                                            #line 4870 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8322 "PrintCLike.cpp"
  append(L"tx");
                                                            #line 4871 "PrintCLike.cpp.template"
                                                                    print(endThrowStmt());
                                                                    print(semicolon());
                                                                  }
                                                                  print(rightBrace());
                                                                }
                                                                else
                                                                {
                                                                  print(isGo() ? L" " : L"\n");
                                                            #line 8333 "PrintCLike.cpp"
  append(L"else");
                                                            #line 4879 "PrintCLike.cpp.template"
                                                                  if (isPython()) print(L":");
                                                                  print(leftBrace());
                                                            #line 8338 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4882 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8343 "PrintCLike.cpp"
  append(L"error(");
                                                            #line 4883 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8347 "PrintCLike.cpp"
  append(L"b1, ");
                                                            #line 4884 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8351 "PrintCLike.cpp"
  append(L"e1, 0, ");
                                                            #line 4885 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8355 "PrintCLike.cpp"
  append(L"l1, t)");
                                                            #line 4886 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  print(rightBrace());
                                                                }
                                                                decreaseIndent();
                                                                print(rightBrace());
                                                            #line 8363 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 4892 "PrintCLike.cpp.template"
                                                                if (! isGo())
                                                                  decreaseIndent();
                                                              }

                                                              if (anyWhitespace)
                                                              {
                                                                if (complexWhitespace)
                                                                {
                                                                  if (! isGo())
                                                                    increaseIndent();
                                                                  openMethod (voidType(), L"", L"skip", L"int code", false, useGlr ? L"ParsingThread" : className.c_str());
                                                                  print(leftBrace());
                                                                  if (useGlr)
                                                                  {
                                                                    if (isJavascript())
                                                                    {
                                                            #line 8382 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var thread = new ParsingThread().copy(thisThread, 0);\n");
  append(L"  thread.setL1(code);\n");
  append(L"  thread.setB1(begin);\n");
  append(L"  thread.setE1(end);");
                                                            #line 4912 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (isGo())
                                                                    {
                                                            #line 8392 "PrintCLike.cpp"
  append(L"\n");
  append(L"  thread := new(ParsingThread).copy(this, 0)\n");
  append(L"  thread.l1 = code\n");
  append(L"  thread.b1 = this.begin\n");
  append(L"  thread.e1 = this.end");
                                                            #line 4919 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 8402 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4923 "PrintCLike.cpp.template"
                                                                      if (isHaxe() || isScala() || isTypescript())
                                                                      {
                                                            #line 8408 "PrintCLike.cpp"
  append(L"var ");
                                                            #line 4925 "PrintCLike.cpp.template"
                                                                      }
                                                                      else if (! isPython())
                                                                      {
                                                            #line 8414 "PrintCLike.cpp"
  append(L"ParsingThread ");
                                                            #line 4928 "PrintCLike.cpp.template"
                                                                      }
                                                                      if (isCpp()) print(L"*");
                                                            #line 8419 "PrintCLike.cpp"
  append(L"thread = ");
                                                            #line 4930 "PrintCLike.cpp.template"
                                                                      if (isCpp()) print(L"(");
                                                                      if (! isPython())
                                                                      {
                                                            #line 8425 "PrintCLike.cpp"
  append(L"new ");
                                                            #line 4933 "PrintCLike.cpp.template"
                                                                      }
                                                                      if (isScala() || isPython())
                                                                      {
                                                                        print(className.c_str());
                                                            #line 8432 "PrintCLike.cpp"
  append(L".");
                                                            #line 4937 "PrintCLike.cpp.template"
                                                                      }
                                                            #line 8436 "PrintCLike.cpp"
  append(L"ParsingThread()");
                                                            #line 4938 "PrintCLike.cpp.template"
                                                                      if (isCpp()) print(L")");
                                                                      print(arrow());
                                                            #line 8441 "PrintCLike.cpp"
  append(L"copy(");
                                                            #line 4940 "PrintCLike.cpp.template"
                                                                      if (isPython())
                                                                      {
                                                            #line 8446 "PrintCLike.cpp"
  append(L"self");
                                                            #line 4942 "PrintCLike.cpp.template"
                                                                      }
                                                                      else
                                                                      {
                                                            #line 8452 "PrintCLike.cpp"
  append(L"this");
                                                            #line 4945 "PrintCLike.cpp.template"
                                                                      }
                                                            #line 8456 "PrintCLike.cpp"
  append(L", 0)");
                                                            #line 4946 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                                      if (isCpp())
                                                                      {
                                                            #line 8462 "PrintCLike.cpp"
  append(L"\n");
  append(L"  thread->stack->unshare();\n");
  append(L"  thread->stack = 0;");
                                                            #line 4951 "PrintCLike.cpp.template"
                                                                      }
                                                            #line 8468 "PrintCLike.cpp"
  append(L"\n");
  append(L"  thread");
                                                            #line 4953 "PrintCLike.cpp.template"
                                                                      print(arrow());
                                                            #line 8473 "PrintCLike.cpp"
  append(L"l1 = code");
                                                            #line 4954 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                            #line 8477 "PrintCLike.cpp"
  append(L"\n");
  append(L"  thread");
                                                            #line 4956 "PrintCLike.cpp.template"
                                                                      print(arrow());
                                                            #line 8482 "PrintCLike.cpp"
  append(L"b1 = ");
                                                            #line 4957 "PrintCLike.cpp.template"
                                                                      if (useGlr) print(thiz());
                                                            #line 8486 "PrintCLike.cpp"
  append(L"begin");
                                                            #line 4958 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                            #line 8490 "PrintCLike.cpp"
  append(L"\n");
  append(L"  thread");
                                                            #line 4960 "PrintCLike.cpp.template"
                                                                      print(arrow());
                                                            #line 8495 "PrintCLike.cpp"
  append(L"e1 = ");
                                                            #line 4961 "PrintCLike.cpp.template"
                                                                      if (useGlr) print(thiz());
                                                            #line 8499 "PrintCLike.cpp"
  append(L"end");
                                                            #line 4962 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                                    }
                                                                  }
                                                                  else
                                                                  {
                                                            #line 8507 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4968 "PrintCLike.cpp.template"
                                                                    print(intVal());
                                                            #line 8512 "PrintCLike.cpp"
  append(L"b0W");
                                                            #line 4969 "PrintCLike.cpp.template"
                                                                    print(assign());
                                                                    print(thiz());
                                                            #line 8517 "PrintCLike.cpp"
  append(L"b0; ");
                                                            #line 4971 "PrintCLike.cpp.template"
                                                                    print(intVal());
                                                            #line 8521 "PrintCLike.cpp"
  append(L"e0W");
                                                            #line 4972 "PrintCLike.cpp.template"
                                                                    print(assign());
                                                                    print(thiz());
                                                            #line 8526 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 4975 "PrintCLike.cpp.template"
                                                                    for (size_t k = 1; k < grammar->k; ++k)
                                                                    {
                                                            #line 8531 "PrintCLike.cpp"
  append(L"; ");
                                                            #line 4977 "PrintCLike.cpp.template"
                                                                      print(intVal());
                                                            #line 8535 "PrintCLike.cpp"
  append(L"l");
                                                            #line 4978 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                            #line 8539 "PrintCLike.cpp"
  append(L"W");
                                                            #line 4979 "PrintCLike.cpp.template"
                                                                      print(assign());
                                                                      print(thiz());
                                                            #line 8544 "PrintCLike.cpp"
  append(L"l");
                                                            #line 4981 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                                      print(semicolon());
                                                            #line 8549 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 4984 "PrintCLike.cpp.template"
                                                                      print(intVal());
                                                            #line 8554 "PrintCLike.cpp"
  append(L"b");
                                                            #line 4985 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                            #line 8558 "PrintCLike.cpp"
  append(L"W");
                                                            #line 4986 "PrintCLike.cpp.template"
                                                                      print(assign());
                                                                      print(thiz());
                                                            #line 8563 "PrintCLike.cpp"
  append(L"b");
                                                            #line 4988 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                            #line 8567 "PrintCLike.cpp"
  append(L"; ");
                                                            #line 4989 "PrintCLike.cpp.template"
                                                                      print(intVal());
                                                            #line 8571 "PrintCLike.cpp"
  append(L"e");
                                                            #line 4990 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                            #line 8575 "PrintCLike.cpp"
  append(L"W");
                                                            #line 4991 "PrintCLike.cpp.template"
                                                                      print(assign());
                                                                      print(thiz());
                                                            #line 8580 "PrintCLike.cpp"
  append(L"e");
                                                            #line 4993 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                                    }
                                                                    print(semicolon());
                                                            #line 8586 "PrintCLike.cpp"
  append(L"\n");
  append(L"\n");
  append(L"  ");
                                                            #line 4998 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8592 "PrintCLike.cpp"
  append(L"l1 = code; ");
                                                            #line 4999 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8596 "PrintCLike.cpp"
  append(L"b1 = ");
                                                            #line 5000 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8600 "PrintCLike.cpp"
  append(L"begin; ");
                                                            #line 5001 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8604 "PrintCLike.cpp"
  append(L"e1 = ");
                                                            #line 5002 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8608 "PrintCLike.cpp"
  append(L"end");
                                                            #line 5003 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                    for (size_t k = 2; k <= grammar->k; ++k)
                                                                    {
                                                            #line 8614 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5007 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 8619 "PrintCLike.cpp"
  append(L"l");
                                                            #line 5008 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                            #line 8623 "PrintCLike.cpp"
  append(L" = 0");
                                                            #line 5009 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                                    }
                                                                  }
                                                                  if (isLrParser)
                                                                  {
                                                            #line 8631 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5015 "PrintCLike.cpp.template"
                                                                    if (useGlr)
                                                                    {
                                                                      if (! isCpp())
                                                                      {
                                                            #line 8639 "PrintCLike.cpp"
  append(L"thread = ");
                                                            #line 5019 "PrintCLike.cpp.template"
                                                                      }
                                                                      if (isJava())
                                                                      {
                                                                        print(className.c_str());
                                                            #line 8646 "PrintCLike.cpp"
  append(L".this.");
                                                            #line 5023 "PrintCLike.cpp.template"
                                                                      }
                                                                      else if (isCSharp() || isCpp() || isHaxe() || isScala() || isTypescript() || isGo() || isPython())
                                                                      {
                                                                        print(thiz());
                                                            #line 8653 "PrintCLike.cpp"
  append(L"parser");
                                                            #line 5027 "PrintCLike.cpp.template"
                                                                        print(arrow());
                                                                      }
                                                                    }
                                                                    else
                                                                    {
                                                                      print(thiz());
                                                                    }
                                                            #line 8663 "PrintCLike.cpp"
  append(L"parse(-1, ");
                                                            #line 5034 "PrintCLike.cpp.template"
                                                                    print(format.toString<wchar_t>(grammar->whitespace->getStateId()));
                                                                    if (tree)
                                                                    {
                                                            #line 8669 "PrintCLike.cpp"
  append(L", ");
                                                            #line 5037 "PrintCLike.cpp.template"
                                                                      print(nullPtr());
                                                                    }
                                                                    if (useGlr)
                                                                    {
                                                            #line 8676 "PrintCLike.cpp"
  append(L", thread");
                                                            #line 5041 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 8680 "PrintCLike.cpp"
  append(L")");
                                                            #line 5042 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                                  else
                                                                  {
                                                            #line 8687 "PrintCLike.cpp"
  append(L"\n");
  append(L"\n");
  append(L"  ");
                                                            #line 5048 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8693 "PrintCLike.cpp"
  append(L"try_");
                                                            #line 5049 "PrintCLike.cpp.template"
                                                                    print(Format::acceptableName<WString>(grammar->whitespace->name).c_str());
                                                                    if (! isScala()) print(L"()");
                                                                    print(semicolon());
                                                                  }
                                                                  if (useGlr)
                                                                  {
                                                                    if (isJavascript())
                                                                    {
                                                            #line 8704 "PrintCLike.cpp"
  append(L"\n");
  append(L"  end = thread.getEnd();");
                                                            #line 5058 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (isCpp())
                                                                    {
                                                            #line 8711 "PrintCLike.cpp"
  append(L"\n");
  append(L"  end = thread->end;\n");
  append(L"  delete thread;");
                                                            #line 5063 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 8719 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5067 "PrintCLike.cpp.template"
                                                                      if (useGlr) print(thiz());
                                                            #line 8724 "PrintCLike.cpp"
  append(L"end = thread");
                                                            #line 5068 "PrintCLike.cpp.template"
                                                                      print(arrow());
                                                            #line 8728 "PrintCLike.cpp"
  append(L"end");
                                                            #line 5069 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                                    }
                                                                  }
                                                                  else
                                                                  {
                                                            #line 8736 "PrintCLike.cpp"
  append(L"\n");
  append(L"\n");
  append(L"  ");
                                                            #line 5076 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8742 "PrintCLike.cpp"
  append(L"b0 = b0W; ");
                                                            #line 5077 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 8746 "PrintCLike.cpp"
  append(L"e0 = e0W");
                                                            #line 5078 "PrintCLike.cpp.template"
                                                                    for (size_t k = 1; k < grammar->k; ++k)
                                                                    {
                                                            #line 8751 "PrintCLike.cpp"
  append(L"; ");
                                                            #line 5080 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 8755 "PrintCLike.cpp"
  append(L"l");
                                                            #line 5081 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                            #line 8759 "PrintCLike.cpp"
  append(L" = l");
                                                            #line 5082 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                            #line 8763 "PrintCLike.cpp"
  append(L"W");
                                                            #line 5083 "PrintCLike.cpp.template"
                                                                      if (isPython())
                                                                      {
                                                            #line 8768 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5086 "PrintCLike.cpp.template"
                                                                      }
                                                                      else
                                                                      {
                                                            #line 8775 "PrintCLike.cpp"
  append(L"; ");
                                                            #line 5089 "PrintCLike.cpp.template"
                                                                      }
                                                            #line 8779 "PrintCLike.cpp"
  append(L"if ");
                                                            #line 5090 "PrintCLike.cpp.template"
                                                                      print(ifLeftParen());
                                                                      print(thiz());
                                                            #line 8784 "PrintCLike.cpp"
  append(L"l");
                                                            #line 5092 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                            #line 8788 "PrintCLike.cpp"
  append(L" != 0");
                                                            #line 5093 "PrintCLike.cpp.template"
                                                                      print(ifRightParen());
                                                                      if (isPython())
                                                                      {
                                                                        increaseIndent();
                                                                      }
                                                                      else
                                                                      {
                                                            #line 8798 "PrintCLike.cpp"
  append(L" {");
                                                            #line 5100 "PrintCLike.cpp.template"
                                                                      }
                                                            #line 8802 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5102 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 8807 "PrintCLike.cpp"
  append(L"b");
                                                            #line 5103 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                            #line 8811 "PrintCLike.cpp"
  append(L" = b");
                                                            #line 5104 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                            #line 8815 "PrintCLike.cpp"
  append(L"W; ");
                                                            #line 5105 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 8819 "PrintCLike.cpp"
  append(L"e");
                                                            #line 5106 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                            #line 8823 "PrintCLike.cpp"
  append(L" = e");
                                                            #line 5107 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(k));
                                                            #line 8827 "PrintCLike.cpp"
  append(L"W");
                                                            #line 5108 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(semicolon());
                                                                    if (isPython())
                                                                    {
                                                                      decreaseIndent(grammar->k - 1);
                                                                    }
                                                                    else
                                                                    {
                                                            #line 8838 "PrintCLike.cpp"
  append(L" ");
                                                            #line 5116 "PrintCLike.cpp.template"
                                                                      for (size_t k = 1; k < grammar->k; ++k)
                                                                      {
                                                            #line 8843 "PrintCLike.cpp"
  append(L"}");
                                                            #line 5118 "PrintCLike.cpp.template"
                                                                      }
                                                                    }
                                                                  }
                                                                  print(rightBrace());
                                                            #line 8850 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5123 "PrintCLike.cpp.template"
                                                                  if (! isGo())
                                                                    decreaseIndent();
                                                                }
                                                                if (tree && ! isLrParser)
                                                                {
                                                                  if (! isGo())
                                                                    increaseIndent();
                                                                  openMethod (voidType(), L"", L"whitespace", L"");
                                                                  print(leftBrace());
                                                            #line 8862 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 5133 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                                  print(thiz());
                                                            #line 8868 "PrintCLike.cpp"
  append(L"e0 != ");
                                                            #line 5135 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8872 "PrintCLike.cpp"
  append(L"b1");
                                                            #line 5136 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  increaseIndent();
                                                                  print(leftBrace());
                                                                  decreaseIndent();
                                                            #line 8879 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 5141 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8884 "PrintCLike.cpp"
  append(L"eventHandler");
                                                            #line 5142 "PrintCLike.cpp.template"
                                                                  if (shiftAmbiguity && isTypescript()) print(L"!");
                                                                  print(arrow());
                                                                  if (isGo())
                                                                  {
                                                            #line 8891 "PrintCLike.cpp"
  append(L"W");
                                                            #line 5146 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 8897 "PrintCLike.cpp"
  append(L"w");
                                                            #line 5149 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 8901 "PrintCLike.cpp"
  append(L"hitespace(");
                                                            #line 5150 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8905 "PrintCLike.cpp"
  append(L"e0, ");
                                                            #line 5151 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8909 "PrintCLike.cpp"
  append(L"b1)");
                                                            #line 5152 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 8913 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 5154 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8918 "PrintCLike.cpp"
  append(L"e0 = ");
                                                            #line 5155 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 8922 "PrintCLike.cpp"
  append(L"b1");
                                                            #line 5156 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  increaseIndent();
                                                                  print(rightBrace());
                                                                  decreaseIndent();
                                                                  print(rightBrace());
                                                                  if (! isGo())
                                                                    decreaseIndent();
                                                            #line 8932 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5164 "PrintCLike.cpp.template"
                                                                }
                                                                if (! isGo())
                                                                  increaseIndent();
                                                                openMethod(intType(), L"", L"matchW", L"int tokenSetId", false, useGlr ? L"ParsingThread" : className.c_str());
                                                                print(leftBrace());
                                                                if (isScala())
                                                                {
                                                            #line 8942 "PrintCLike.cpp"
  append(L"\n");
  append(L"  var continue = true\n");
  append(L"  var code = 0\n");
  append(L"  while (continue) {\n");
  append(L"    code = matcher(tokenSetId)");
                                                            #line 5175 "PrintCLike.cpp.template"
                                                                  increaseIndent(2);
                                                                }
                                                                else
                                                                {
                                                                  if (! isPython())
                                                                  {
                                                            #line 8955 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5182 "PrintCLike.cpp.template"
                                                                    print((isJavascript() || isTypescript() || isHaxe() || isGo()) ? L"var" : L"int");
                                                            #line 8960 "PrintCLike.cpp"
  append(L" code");
                                                            #line 5183 "PrintCLike.cpp.template"
                                                                    if (isTypescript())
                                                                    {
                                                            #line 8965 "PrintCLike.cpp"
  append(L": number");
                                                            #line 5185 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (isGo())
                                                                    {
                                                            #line 8971 "PrintCLike.cpp"
  append(L" int");
                                                            #line 5188 "PrintCLike.cpp.template"
                                                                    }
                                                                    if (isHaxe())
                                                                    {
                                                            #line 8977 "PrintCLike.cpp"
  append(L" = 0");
                                                            #line 5191 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(semicolon());
                                                                  }
                                                                  if (isHaxe() || isPython())
                                                                  {
                                                            #line 8985 "PrintCLike.cpp"
  append(L"\n");
  append(L"  while ");
                                                            #line 5197 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                                    print(isPython() ? L"T" : L"t");
                                                            #line 8991 "PrintCLike.cpp"
  append(L"rue");
                                                            #line 5199 "PrintCLike.cpp.template"
                                                                    print(ifRightParen());
                                                                  }
                                                                  else
                                                                  {
                                                            #line 8998 "PrintCLike.cpp"
  append(L"\n");
  append(L"  for");
                                                            #line 5204 "PrintCLike.cpp.template"
                                                                    if (! isGo())
                                                                    {
                                                            #line 9004 "PrintCLike.cpp"
  append(L" (;;)");
                                                            #line 5206 "PrintCLike.cpp.template"
                                                                    }
                                                                  }
                                                                  increaseIndent();
                                                                  print(leftBrace());
                                                                  increaseIndent();
                                                            #line 9012 "PrintCLike.cpp"
  append(L"\n");
  append(L"code = ");
                                                            #line 5212 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 9017 "PrintCLike.cpp"
  append(L"match(tokenSetId)");
                                                            #line 5213 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                if (simpleWhitespace)
                                                                {
                                                                  printMatch(0,
                                                                             0,
                                                                             0,
                                                                             grammar->simpleWhitespaceIntroducers,
                                                                             IFNOT,
                                                                             false,
                                                                             0,
                                                                             L"if");
                                                                  increaseIndent();
                                                                }
                                                                if (complexWhitespace)
                                                                {
                                                                  printMatch(0,
                                                                             0,
                                                                             0,
                                                                             grammar->complexWhitespaceIntroducers,
                                                                             IFNOT,
                                                                             false,
                                                                             0,
                                                                             L"if");
                                                                  if (isScala())
                                                                  {
                                                            #line 9046 "PrintCLike.cpp"
  append(L"\n");
  append(L"  continue = false\n");
  append(L"}\n");
  append(L"else {\n");
  append(L"  ");
                                                            #line 5243 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 9054 "PrintCLike.cpp"
  append(L"skip(code)\n");
  append(L"}");
                                                            #line 5245 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 9061 "PrintCLike.cpp"
  append(L"\n");
  append(L"  break");
                                                            #line 5249 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                    print(rightBrace());
                                                            #line 9067 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5252 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 9071 "PrintCLike.cpp"
  append(L"skip(code);");
                                                            #line 5253 "PrintCLike.cpp.template"
                                                                  }
                                                                }
                                                                else if (isScala())
                                                                {
                                                            #line 9078 "PrintCLike.cpp"
  append(L"\n");
  append(L"continue = false");
                                                            #line 5258 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 9085 "PrintCLike.cpp"
  append(L"\n");
  append(L"break");
                                                            #line 5262 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                if (simpleWhitespace)
                                                                {
                                                                  decreaseIndent();
                                                                  print(rightBrace());
                                                                }
                                                                decreaseIndent();
                                                                print(rightBrace());
                                                                decreaseIndent();
                                                            #line 9099 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5273 "PrintCLike.cpp.template"
                                                                if (! isScala())
                                                                {
                                                            #line 9105 "PrintCLike.cpp"
  append(L"return ");
                                                            #line 5275 "PrintCLike.cpp.template"
                                                                }
                                                            #line 9109 "PrintCLike.cpp"
  append(L"code");
                                                            #line 5276 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                print(rightBrace());
                                                            #line 9114 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5279 "PrintCLike.cpp.template"
                                                                if (! isGo())
                                                                  decreaseIndent();
                                                                printLookaheadMethods(grammar->lookaheadSets.lookaheadWCount, true);
                                                              }
                                                              printLookaheadMethods(grammar->lookaheadSets.lookaheadCount, false);

                                                              if (! isGo())
                                                                increaseIndent();

                                                              if (isScala())
                                                              {
                                                                if (! interfaceName.empty())
                                                                {
                                                            #line 9130 "PrintCLike.cpp"
  append(L"\n");
  append(L"def parse(): Unit = {\n");
  append(L"  parse_");
                                                            #line 5294 "PrintCLike.cpp.template"
                                                                  print(Format::acceptableName<WString>(grammar->startSymbol()->name).c_str());
                                                            #line 9136 "PrintCLike.cpp"
  append(L"()\n");
  append(L"}\n");
                                                            #line 5297 "PrintCLike.cpp.template"
                                                                }
                                                                if (memoization)
                                                                {
                                                                  int bits = Math::bits(grammar->conflictCount);
                                                            #line 9144 "PrintCLike.cpp"
  append(L"\n");
  append(L"private def memoize(i: Int, e: Int, v: Int): Unit = {\n");
  append(L"  memo.put((e << ");
                                                            #line 5303 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(bits));
                                                            #line 9150 "PrintCLike.cpp"
  append(L") + i, v)\n");
  append(L"}\n");
  append(L"\n");
  append(L"private def memoized(i: Int, e: Int) = {\n");
  append(L"  memo.getOrElse((e << ");
                                                            #line 5308 "PrintCLike.cpp.template"
                                                                  print(format.toString<wchar_t>(bits));
                                                            #line 9158 "PrintCLike.cpp"
  append(L") + i, 0)\n");
  append(L"}\n");
                                                            #line 5311 "PrintCLike.cpp.template"
                                                                }
                                                            #line 9163 "PrintCLike.cpp"
  append(L"\n");
  append(L"def error(b: Int, e: Int, s: Int, l: Int, t: Int): Int = {");
                                                            #line 5313 "PrintCLike.cpp.template"
                                                              }
                                                              else
                                                              {
                                                                const wchar_t *returnType = isTypescript() && ! grammar->noThrow ? voidType() : L"int ";
                                                                openMethod (returnType, L"", L"error", L"int b, int e, int s, int l, int t", false, useGlr ? L"ParsingThread" : className.c_str());
                                                                print(leftBrace());
                                                              }
                                                              if (hasBacktracking)
                                                              {
                                                                increaseIndent();
                                                            #line 9177 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 5324 "PrintCLike.cpp.template"
                                                                print(ifLeftParen());
                                                                if (grammar->noThrow)
                                                                {
                                                                  print(thiz());
                                                            #line 9185 "PrintCLike.cpp"
  append(L"viable ");
                                                            #line 5328 "PrintCLike.cpp.template"
                                                                  if (isPython())
                                                                  {
                                                            #line 9190 "PrintCLike.cpp"
  append(L"and");
                                                            #line 5330 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 9196 "PrintCLike.cpp"
  append(L"&&");
                                                            #line 5333 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 9200 "PrintCLike.cpp"
  append(L" ");
                                                            #line 5334 "PrintCLike.cpp.template"
                                                                }
                                                            #line 9204 "PrintCLike.cpp"
  append(L"e >= ");
                                                            #line 5335 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9208 "PrintCLike.cpp"
  append(L"ex");
                                                            #line 5336 "PrintCLike.cpp.template"
                                                                print(ifRightParen());
                                                                print(leftBrace());
                                                            #line 9213 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5339 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9218 "PrintCLike.cpp"
  append(L"bx = b");
                                                            #line 5340 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 9222 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5342 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9227 "PrintCLike.cpp"
  append(L"ex = e");
                                                            #line 5343 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 9231 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5345 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9236 "PrintCLike.cpp"
  append(L"sx = s");
                                                            #line 5346 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 9240 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5348 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9245 "PrintCLike.cpp"
  append(L"lx = l");
                                                            #line 5349 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 9249 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5351 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9254 "PrintCLike.cpp"
  append(L"tx = t");
                                                            #line 5352 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                print(rightBrace());
                                                                decreaseIndent();
                                                                if (grammar->noThrow)
                                                                {
                                                            #line 9262 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5358 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 9267 "PrintCLike.cpp"
  append(L"viable = ");
                                                            #line 5359 "PrintCLike.cpp.template"
                                                                  if (isPython())
                                                                  {
                                                            #line 9272 "PrintCLike.cpp"
  append(L"F");
                                                            #line 5361 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 9278 "PrintCLike.cpp"
  append(L"f");
                                                            #line 5364 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 9282 "PrintCLike.cpp"
  append(L"alse");
                                                            #line 5365 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 9286 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return -s");
                                                            #line 5367 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                                else
                                                                {
                                                                  printFlush(1, true);
                                                            #line 9295 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5373 "PrintCLike.cpp.template"
                                                                  print(beginThrowStmt());
                                                                  print(thiz());
                                                            #line 9301 "PrintCLike.cpp"
  append(L"bx, ");
                                                            #line 5375 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 9305 "PrintCLike.cpp"
  append(L"ex, ");
                                                            #line 5376 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 9309 "PrintCLike.cpp"
  append(L"sx, ");
                                                            #line 5377 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 9313 "PrintCLike.cpp"
  append(L"lx, ");
                                                            #line 5378 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 9317 "PrintCLike.cpp"
  append(L"tx");
                                                            #line 5379 "PrintCLike.cpp.template"
                                                                  print(endThrowStmt());
                                                                  print(semicolon());
                                                                }
                                                              }
                                                              else
                                                              {
                                                                printFlush(1, true);
                                                            #line 9327 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5387 "PrintCLike.cpp.template"
                                                                if (isGo())
                                                                {
                                                            #line 9333 "PrintCLike.cpp"
  append(L"panic(&ParseError{b, e, s, l, t");
                                                            #line 5389 "PrintCLike.cpp.template"
                                                                  if (rejectsAmbiguity())
                                                                  {
                                                            #line 9338 "PrintCLike.cpp"
  append(L", false");
                                                            #line 5391 "PrintCLike.cpp.template"
                                                                    if (tree)
                                                                    {
                                                            #line 9343 "PrintCLike.cpp"
  append(L", nil");
                                                            #line 5393 "PrintCLike.cpp.template"
                                                                    }
                                                                  }
                                                            #line 9348 "PrintCLike.cpp"
  append(L"})");
                                                            #line 5395 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                                  print(beginThrowStmt());
                                                            #line 9355 "PrintCLike.cpp"
  append(L"b, e, s, l, t");
                                                            #line 5399 "PrintCLike.cpp.template"
                                                                  print(endThrowStmt());
                                                                  print(semicolon());
                                                                }
                                                              }
                                                              print(rightBrace());
                                                            #line 9363 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5405 "PrintCLike.cpp.template"
                                                              if (! isGo())
                                                                decreaseIndent();
                                                              if (isScala())
                                                              {
                                                                printInstanceCode();
                                                              }
                                                              privateVars();
                                                            }

                                                            void PrintCLike::printStackAllocation()
                                                            {
                                                              Trace("PrintCLike::printStackAllocation");
                                                            #line 9378 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5419 "PrintCLike.cpp.template"
                                                              print(thiz());
                                                            #line 9383 "PrintCLike.cpp"
  append(L"stack = ");
                                                            #line 5420 "PrintCLike.cpp.template"
                                                              if (isGo())
                                                              {
                                                            #line 9388 "PrintCLike.cpp"
  append(L"&StackNode{");
                                                            #line 5422 "PrintCLike.cpp.template"
                                                              }
                                                              else
                                                              {
                                                                if (! isPython())
                                                                {
                                                            #line 9396 "PrintCLike.cpp"
  append(L"new ");
                                                            #line 5427 "PrintCLike.cpp.template"
                                                                }
                                                                if (! isHaxe() && ! isTypescript()) print(staticPrefix());
                                                            #line 9401 "PrintCLike.cpp"
  append(L"StackNode(");
                                                            #line 5429 "PrintCLike.cpp.template"
                                                              }
                                                              print(thiz());
                                                            #line 9406 "PrintCLike.cpp"
  append(L"state, ");
                                                            #line 5431 "PrintCLike.cpp.template"
                                                              if (grammar->states->hasLookback)
                                                              {
                                                            #line 9411 "PrintCLike.cpp"
  append(L"lookback, ");
                                                            #line 5433 "PrintCLike.cpp.template"
                                                              }
                                                            #line 9415 "PrintCLike.cpp"
  append(L"pos, ");
                                                            #line 5434 "PrintCLike.cpp.template"
                                                              print(thiz());
                                                            #line 9419 "PrintCLike.cpp"
  append(L"stack");
                                                            #line 5435 "PrintCLike.cpp.template"
                                                              print(isGo() ? L"}" : L")");
                                                              print(semicolon());
                                                            #line 9424 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5438 "PrintCLike.cpp.template"
                                                              print(thiz());
                                                            #line 9429 "PrintCLike.cpp"
  append(L"state = shift");
                                                            #line 5439 "PrintCLike.cpp.template"
                                                              print(semicolon());
                                                            }

                                                            void PrintCLike::printStackPop()
                                                            {
                                                              Trace("PrintCLike::printStackPop");
                                                            #line 9438 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 5447 "PrintCLike.cpp.template"
                                                              print(intVar());
                                                            #line 9443 "PrintCLike.cpp"
  append(L"n");
                                                            #line 5448 "PrintCLike.cpp.template"
                                                              print(assign());
                                                            #line 9447 "PrintCLike.cpp"
  append(L"symbols");
                                                            #line 5449 "PrintCLike.cpp.template"
                                                              print(semicolon());
                                                            #line 9451 "PrintCLike.cpp"
  append(L"\n");
  append(L"    if ");
                                                            #line 5451 "PrintCLike.cpp.template"
                                                              print(ifLeftParen());
                                                            #line 9456 "PrintCLike.cpp"
  append(L"shift >= 0");
                                                            #line 5452 "PrintCLike.cpp.template"
                                                              print(ifRightParen());
                                                              printIndented(2, leftBrace());
                                                            #line 9461 "PrintCLike.cpp"
  append(L"\n");
  append(L"      n -= 1");
                                                            #line 5455 "PrintCLike.cpp.template"
                                                              print(semicolon());
                                                              printIndented(2, rightBrace());
                                                            #line 9467 "PrintCLike.cpp"
  append(L"\n");
  append(L"    if ");
                                                            #line 5458 "PrintCLike.cpp.template"
                                                              print(ifLeftParen());
                                                            #line 9472 "PrintCLike.cpp"
  append(L"n > 0");
                                                            #line 5459 "PrintCLike.cpp.template"
                                                              print(ifRightParen());
                                                              printIndented(2, leftBrace());
                                                              if (isCpp())
                                                              {
                                                            #line 9479 "PrintCLike.cpp"
  append(L"\n");
  append(L"      stack = stack->pop(n - 1);\n");
  append(L"      state = stack->state;");
                                                            #line 5465 "PrintCLike.cpp.template"
                                                                if (tree)
                                                                {
                                                            #line 9486 "PrintCLike.cpp"
  append(L"\n");
  append(L"      bs = stack->pos;");
                                                            #line 5468 "PrintCLike.cpp.template"
                                                                }
                                                            #line 9491 "PrintCLike.cpp"
  append(L"\n");
  append(L"      stack = stack->pop(1);");
                                                            #line 5470 "PrintCLike.cpp.template"
                                                              }
                                                              else
                                                              {
                                                            #line 9498 "PrintCLike.cpp"
  append(L"\n");
  append(L"      ");
                                                            #line 5474 "PrintCLike.cpp.template"
                                                                if (isHaxe())
                                                                {
                                                            #line 9504 "PrintCLike.cpp"
  append(L"for (i in 1...n)");
                                                            #line 5476 "PrintCLike.cpp.template"
                                                                }
                                                                else if (isScala())
                                                                {
                                                            #line 9510 "PrintCLike.cpp"
  append(L"for (i <- 2 to n)");
                                                            #line 5479 "PrintCLike.cpp.template"
                                                                }
                                                                else if (isPython())
                                                                {
                                                            #line 9516 "PrintCLike.cpp"
  append(L"for _ in range(n - 1):");
                                                            #line 5482 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 9522 "PrintCLike.cpp"
  append(L"for ");
                                                            #line 5485 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                                  print(intVar());
                                                            #line 9527 "PrintCLike.cpp"
  append(L"i");
                                                            #line 5487 "PrintCLike.cpp.template"
                                                                  print(assign());
                                                            #line 9531 "PrintCLike.cpp"
  append(L"1; i < n; i++");
                                                            #line 5488 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                }
                                                                printIndented(3, leftBrace());
                                                            #line 9537 "PrintCLike.cpp"
  append(L"\n");
  append(L"        ");
                                                            #line 5492 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9542 "PrintCLike.cpp"
  append(L"stack = ");
                                                            #line 5493 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9546 "PrintCLike.cpp"
  append(L"stack.link");
                                                            #line 5494 "PrintCLike.cpp.template"
                                                                if (isTypescript()) print(L"!");
                                                                print(semicolon());
                                                                printIndented(3, rightBrace());
                                                            #line 9552 "PrintCLike.cpp"
  append(L"\n");
  append(L"      ");
                                                            #line 5498 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9557 "PrintCLike.cpp"
  append(L"state = ");
                                                            #line 5499 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9561 "PrintCLike.cpp"
  append(L"stack");
                                                            #line 5500 "PrintCLike.cpp.template"
                                                                print(arrow());
                                                            #line 9565 "PrintCLike.cpp"
  append(L"state");
                                                            #line 5501 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                if (tree)
                                                                {
                                                            #line 9571 "PrintCLike.cpp"
  append(L"\n");
  append(L"      ");
                                                            #line 5505 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 9576 "PrintCLike.cpp"
  append(L"bs = ");
                                                            #line 5506 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 9580 "PrintCLike.cpp"
  append(L"stack");
                                                            #line 5507 "PrintCLike.cpp.template"
                                                                  print(arrow());
                                                            #line 9584 "PrintCLike.cpp"
  append(L"pos");
                                                            #line 5508 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                            #line 9589 "PrintCLike.cpp"
  append(L"\n");
  append(L"      ");
                                                            #line 5511 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9594 "PrintCLike.cpp"
  append(L"stack = ");
                                                            #line 5512 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9598 "PrintCLike.cpp"
  append(L"stack.link");
                                                            #line 5513 "PrintCLike.cpp.template"
                                                                if (isTypescript()) print(L"!");
                                                                print(semicolon());
                                                              }
                                                              if (tree)
                                                              {
                                                            #line 9606 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 5519 "PrintCLike.cpp.template"
                                                                printIndented(2, elseWithBraces());
                                                            #line 9611 "PrintCLike.cpp"
  append(L"\n");
  append(L"      ");
                                                            #line 5521 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 9616 "PrintCLike.cpp"
  append(L"bs = pos");
                                                            #line 5522 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                printIndented(2, rightBrace());
                                                              }
                                                              else
                                                              {
                                                                printIndented(2, rightBrace());
                                                              }
                                                            }

                                                            void PrintCLike::printCountMethod()
                                                            {
                                                              Trace("PrintCLike::printCountMethod");

                                                              const wchar_t *clazz = useGlr ? L"StackNode" : className.c_str();
                                                              if (grammar->states->hasLookback)
                                                              {
                                                            #line 9635 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5539 "PrintCLike.cpp.template"
                                                                openMethod(intType(), L"", L"lookback", L"int x, int y", false, clazz);
                                                                const wchar_t *lookback = isGo() ? L"lookback" : L"LOOKBACK";
                                                                print(leftBrace());
                                                                increaseIndent();
                                                                if (isGo())
                                                                {
                                                            #line 9644 "PrintCLike.cpp"
  append(L"\n");
  append(L"i := lookback[y]\n");
  append(L"l := lookback[i]\n");
  append(L"for l > x {");
                                                            #line 5548 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 9653 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5552 "PrintCLike.cpp.template"
                                                                  print(intVar());
                                                            #line 9657 "PrintCLike.cpp"
  append(L"i");
                                                            #line 5553 "PrintCLike.cpp.template"
                                                                  print(assign());
                                                                  print(staticPrefix());
                                                                  print(lookback);
                                                                  print(leftbracket());
                                                            #line 9664 "PrintCLike.cpp"
  append(L"y");
                                                            #line 5557 "PrintCLike.cpp.template"
                                                                  print(rightbracket());
                                                                  print(semicolon());
                                                            #line 9669 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5560 "PrintCLike.cpp.template"
                                                                  print(intVar());
                                                            #line 9673 "PrintCLike.cpp"
  append(L"l");
                                                            #line 5561 "PrintCLike.cpp.template"
                                                                  print(assign());
                                                                  print(staticPrefix());
                                                                  print(lookback);
                                                                  print(leftbracket());
                                                            #line 9680 "PrintCLike.cpp"
  append(L"i");
                                                            #line 5565 "PrintCLike.cpp.template"
                                                                  print(rightbracket());
                                                                  print(semicolon());
                                                            #line 9685 "PrintCLike.cpp"
  append(L"\n");
  append(L"while ");
                                                            #line 5568 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                            #line 9690 "PrintCLike.cpp"
  append(L"l > x");
                                                            #line 5569 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  print(leftBrace());
                                                                }
                                                            #line 9696 "PrintCLike.cpp"
  append(L"\n");
  append(L"  i += 2");
                                                            #line 5573 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 9701 "PrintCLike.cpp"
  append(L"\n");
  append(L"  l = ");
                                                            #line 5575 "PrintCLike.cpp.template"
                                                                print(staticPrefix());
                                                                print(lookback);
                                                                print(leftbracket());
                                                            #line 9708 "PrintCLike.cpp"
  append(L"i");
                                                            #line 5578 "PrintCLike.cpp.template"
                                                                print(rightbracket());
                                                                print(semicolon());
                                                                print(rightBrace());
                                                            #line 9714 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 5582 "PrintCLike.cpp.template"
                                                                print(ifLeftParen());
                                                            #line 9719 "PrintCLike.cpp"
  append(L"l < x");
                                                            #line 5583 "PrintCLike.cpp.template"
                                                                print(ifRightParen());
                                                                print(leftBrace());
                                                            #line 9724 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5586 "PrintCLike.cpp.template"
                                                                print(returnKeyword());
                                                            #line 9729 "PrintCLike.cpp"
  append(L"0");
                                                            #line 5587 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 9733 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5589 "PrintCLike.cpp.template"
                                                                print(elseWithBraces());
                                                            #line 9737 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5591 "PrintCLike.cpp.template"
                                                                print(returnKeyword());
                                                                print(staticPrefix());
                                                                print(lookback);
                                                                print(leftbracket());
                                                            #line 9745 "PrintCLike.cpp"
  append(L"i + 1");
                                                            #line 5595 "PrintCLike.cpp.template"
                                                                print(rightbracket());
                                                                print(semicolon());
                                                                print(rightBrace());
                                                                decreaseIndent();
                                                                print(rightBrace());
                                                            #line 9753 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5601 "PrintCLike.cpp.template"
                                                                if (isJavascript() && useGlr)
                                                                {
                                                            #line 9758 "PrintCLike.cpp"
  append(L"\n");
  append(L"this.count = function(code)\n");
                                                            #line 5605 "PrintCLike.cpp.template"
                                                                }
                                                                else if (isTypescript() && useGlr)
                                                                {
                                                            #line 9765 "PrintCLike.cpp"
  append(L"\n");
  append(L"public count(code: number)\n");
                                                            #line 5610 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                                  openMethod(intType(), L"", L"count", L"int code", false, clazz);
                                                                }
                                                                print(leftBrace());
                                                                increaseIndent();
                                                            #line 9776 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5618 "PrintCLike.cpp.template"
                                                                print(intVar());
                                                            #line 9780 "PrintCLike.cpp"
  append(L"count");
                                                            #line 5619 "PrintCLike.cpp.template"
                                                                print(assign());
                                                            #line 9784 "PrintCLike.cpp"
  append(L"0");
                                                            #line 5620 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                int stackElementSize = tree ? 3 : 2;
                                                                if (isHaxe() || isScala())
                                                                {
                                                                  if (useGlr)
                                                                  {
                                                            #line 9793 "PrintCLike.cpp"
  append(L"\n");
  append(L"var node = this");
                                                            #line 5627 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                    if (isScala())
                                                                    {
                                                            #line 9800 "PrintCLike.cpp"
  append(L"\n");
  append(L"var c = code");
                                                            #line 5631 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 9805 "PrintCLike.cpp"
  append(L"\n");
  append(L"while ");
                                                            #line 5633 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                            #line 9810 "PrintCLike.cpp"
  append(L"node.state >= 0");
                                                            #line 5634 "PrintCLike.cpp.template"
                                                                    print(ifRightParen());
                                                                    print(leftBrace());
                                                                    if (isScala())
                                                                    {
                                                            #line 9817 "PrintCLike.cpp"
  append(L"\n");
  append(L"  c = lookback(node.code, c)\n");
  append(L"  if (c == 0) return count\n");
  append(L"  count += 1");
                                                            #line 5641 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 9826 "PrintCLike.cpp"
  append(L"\n");
  append(L"  code = lookback(node.code, code);\n");
  append(L"  if ");
                                                            #line 5646 "PrintCLike.cpp.template"
                                                                      print(ifLeftParen());
                                                            #line 9832 "PrintCLike.cpp"
  append(L"code == 0");
                                                            #line 5647 "PrintCLike.cpp.template"
                                                                      print(ifRightParen());
                                                            #line 9836 "PrintCLike.cpp"
  append(L"\n");
  append(L"    break");
                                                            #line 5650 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                            #line 9841 "PrintCLike.cpp"
  append(L"\n");
  append(L"  count++");
                                                            #line 5652 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                                    }
                                                            #line 9847 "PrintCLike.cpp"
  append(L"\n");
  append(L"  node = node.link");
                                                            #line 5655 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                                  else
                                                                  {
                                                            #line 9855 "PrintCLike.cpp"
  append(L"\n");
  append(L"var t = top");
                                                            #line 5660 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 9860 "PrintCLike.cpp"
  append(L"\n");
  append(L"var c = code");
                                                            #line 5662 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 9865 "PrintCLike.cpp"
  append(L"\n");
  append(L"while (t >= 0)");
                                                            #line 5664 "PrintCLike.cpp.template"
                                                                    print(leftBrace());
                                                            #line 9870 "PrintCLike.cpp"
  append(L"\n");
  append(L"  c = lookback(iStack");
                                                            #line 5666 "PrintCLike.cpp.template"
                                                                    print(leftbracket());
                                                            #line 9875 "PrintCLike.cpp"
  append(L"t");
                                                            #line 5667 "PrintCLike.cpp.template"
                                                                    print(rightbracket());
                                                            #line 9879 "PrintCLike.cpp"
  append(L", c)");
                                                            #line 5668 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 9883 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 5670 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                            #line 9888 "PrintCLike.cpp"
  append(L"c == 0");
                                                            #line 5671 "PrintCLike.cpp.template"
                                                                    print(ifRightParen());
                                                            #line 9892 "PrintCLike.cpp"
  append(L" return count");
                                                            #line 5672 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 9896 "PrintCLike.cpp"
  append(L"\n");
  append(L"  count += 1");
                                                            #line 5674 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                            #line 9901 "PrintCLike.cpp"
  append(L"\n");
  append(L"  t -= ");
                                                            #line 5676 "PrintCLike.cpp.template"
                                                                    print(format.toString<wchar_t>(stackElementSize));
                                                                    print(semicolon());
                                                                  }
                                                                }
                                                                else
                                                                {
                                                                  if (useGlr)
                                                                  {
                                                                    if (isPython())
                                                                    {
                                                            #line 9915 "PrintCLike.cpp"
  append(L"\n");
  append(L"node = self\n");
  append(L"while ");
                                                            #line 5688 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 9923 "PrintCLike.cpp"
  append(L"\n");
  append(L"for ");
                                                            #line 5692 "PrintCLike.cpp.template"
                                                                      print(ifLeftParen());
                                                                      if (isJavascript() || isTypescript())
                                                                      {
                                                            #line 9930 "PrintCLike.cpp"
  append(L"var ");
                                                            #line 5695 "PrintCLike.cpp.template"
                                                                      }
                                                                      else if (!isGo())
                                                                      {
                                                            #line 9936 "PrintCLike.cpp"
  append(L"StackNode ");
                                                            #line 5698 "PrintCLike.cpp.template"
                                                                      }
                                                                      if (isCpp()) print(L"*");
                                                            #line 9941 "PrintCLike.cpp"
  append(L"node");
                                                            #line 5700 "PrintCLike.cpp.template"
                                                                      if (isTypescript())
                                                                      {
                                                            #line 9946 "PrintCLike.cpp"
  append(L": StackNode | null");
                                                            #line 5702 "PrintCLike.cpp.template"
                                                                      }
                                                                      print(assign());
                                                            #line 9951 "PrintCLike.cpp"
  append(L"this; ");
                                                            #line 5704 "PrintCLike.cpp.template"
                                                                    }
                                                            #line 9955 "PrintCLike.cpp"
  append(L"node");
                                                            #line 5705 "PrintCLike.cpp.template"
                                                                    if (isTypescript()) print(L"!");
                                                                    print(arrow());
                                                            #line 9960 "PrintCLike.cpp"
  append(L"state >= 0");
                                                            #line 5707 "PrintCLike.cpp.template"
                                                                    if (isPython())
                                                                    {
                                                            #line 9965 "PrintCLike.cpp"
  append(L":");
                                                            #line 5709 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 9971 "PrintCLike.cpp"
  append(L"; node = node");
                                                            #line 5712 "PrintCLike.cpp.template"
                                                                      if (isTypescript()) print(L"!");
                                                                      print(arrow());
                                                            #line 9976 "PrintCLike.cpp"
  append(L"link");
                                                            #line 5714 "PrintCLike.cpp.template"
                                                                      print(ifRightParen());
                                                                    }
                                                                    print(leftBrace());
                                                            #line 9982 "PrintCLike.cpp"
  append(L"\n");
  append(L"  code = ");
                                                            #line 5718 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                                    print(isGo() ? L"L" : L"l");
                                                            #line 9988 "PrintCLike.cpp"
  append(L"ookback(node");
                                                            #line 5720 "PrintCLike.cpp.template"
                                                                    if (isTypescript()) print(L"!");
                                                                    print(arrow());
                                                            #line 9993 "PrintCLike.cpp"
  append(L"code, code)");
                                                            #line 5722 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                                  else
                                                                  {
                                                                    if (isPython())
                                                                    {
                                                            #line 10002 "PrintCLike.cpp"
  append(L"\n");
  append(L"t");
                                                            #line 5729 "PrintCLike.cpp.template"
                                                                      print(assign());
                                                                      print(thiz());
                                                            #line 10008 "PrintCLike.cpp"
  append(L"top");
                                                            #line 5731 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                            #line 10012 "PrintCLike.cpp"
  append(L"\n");
  append(L"while ");
                                                            #line 5733 "PrintCLike.cpp.template"
                                                                      print(ifLeftParen());
                                                                      print(intVar());
                                                            #line 10018 "PrintCLike.cpp"
  append(L"t >= 0");
                                                            #line 5735 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 10024 "PrintCLike.cpp"
  append(L"\n");
  append(L"for ");
                                                            #line 5739 "PrintCLike.cpp.template"
                                                                      print(ifLeftParen());
                                                                      print(intVar());
                                                            #line 10030 "PrintCLike.cpp"
  append(L"t");
                                                            #line 5741 "PrintCLike.cpp.template"
                                                                      print(assign());
                                                                      print(thiz());
                                                            #line 10035 "PrintCLike.cpp"
  append(L"top; t >= 0; t -= ");
                                                            #line 5743 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(stackElementSize));
                                                                    }
                                                                    print(ifRightParen());
                                                                    print(leftBrace());
                                                            #line 10042 "PrintCLike.cpp"
  append(L"\n");
  append(L"  code = ");
                                                            #line 5748 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 10047 "PrintCLike.cpp"
  append(L"lookback(");
                                                            #line 5749 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 10051 "PrintCLike.cpp"
  append(L"iStack[t], code)");
                                                            #line 5750 "PrintCLike.cpp.template"
                                                                    print(semicolon());
                                                                  }
                                                            #line 10056 "PrintCLike.cpp"
  append(L"\n");
  append(L"  if ");
                                                            #line 5753 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                            #line 10061 "PrintCLike.cpp"
  append(L"code == 0");
                                                            #line 5754 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  increaseIndent();
                                                                  print(leftBrace());
                                                            #line 10067 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5758 "PrintCLike.cpp.template"
                                                                  if (! isHaxe() && ! isScala())
                                                                  {
                                                            #line 10073 "PrintCLike.cpp"
  append(L"break");
                                                            #line 5760 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 10079 "PrintCLike.cpp"
  append(L"return count");
                                                            #line 5763 "PrintCLike.cpp.template"
                                                                  }
                                                                  print(semicolon());
                                                                  print(rightBrace());
                                                                  decreaseIndent();
                                                            #line 10086 "PrintCLike.cpp"
  append(L"\n");
  append(L"  count += 1");
                                                            #line 5768 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  if (isPython())
                                                                  {
                                                                    if (useGlr)
                                                                    {
                                                            #line 10095 "PrintCLike.cpp"
  append(L"\n");
  append(L"  node = node.link");
                                                            #line 5774 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 10102 "PrintCLike.cpp"
  append(L"\n");
  append(L"  t -= ");
                                                            #line 5778 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(stackElementSize));
                                                                    }
                                                                  }
                                                                }
                                                                print(rightBrace());
                                                            #line 10111 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5784 "PrintCLike.cpp.template"
                                                                print(returnKeyword());
                                                            #line 10115 "PrintCLike.cpp"
  append(L"count");
                                                            #line 5785 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                decreaseIndent();
                                                                print(rightBrace());
                                                                if (isJavascript() && useGlr)
                                                                {
                                                            #line 10123 "PrintCLike.cpp"
  append(L";");
                                                            #line 5790 "PrintCLike.cpp.template"
                                                                }
                                                              }
                                                            }

                                                            void PrintCLike::printLookaheadMethods(size_t lookaheadMethods, bool withWhitespace)
                                                            {
                                                              Trace("PrintCLike::printLookaheadMethods");

                                                              if (! isLrParser)
                                                              {
                                                                for (size_t k = 1; k <= lookaheadMethods; ++k)
                                                                {
                                                                  if (! isGo())
                                                                    increaseIndent();
                                                                  WString name(L"lookahead");
                                                                  name += format.toString<wchar_t>(k);
                                                                  name += withWhitespace ? L"W" : L"";
                                                                  WString args(k == 1 || ! unlimitedLookahead ? L"" : L"int prefix, ");
                                                                  args += L"int tokenSetId";
                                                                  openMethod(voidType(), L"", name.c_str(), args.c_str());
                                                                  print(leftBrace());
                                                                  wchar_t *kAsString = format.toString<wchar_t>(k);
                                                                  increaseIndent();
                                                            #line 10149 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 5814 "PrintCLike.cpp.template"
                                                                  print(ifLeftParen());
                                                                  print(thiz());
                                                            #line 10155 "PrintCLike.cpp"
  append(L"l");
                                                            #line 5816 "PrintCLike.cpp.template"
                                                                  print(kAsString);
                                                            #line 10159 "PrintCLike.cpp"
  append(L" == 0");
                                                            #line 5817 "PrintCLike.cpp.template"
                                                                  print(ifRightParen());
                                                                  print(leftBrace());
                                                            #line 10164 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5820 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 10169 "PrintCLike.cpp"
  append(L"l");
                                                            #line 5821 "PrintCLike.cpp.template"
                                                                  print(kAsString);
                                                            #line 10173 "PrintCLike.cpp"
  append(L" = ");
                                                            #line 5822 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 10177 "PrintCLike.cpp"
  append(L"match");
                                                            #line 5823 "PrintCLike.cpp.template"
                                                                  if (withWhitespace)
                                                                  {
                                                            #line 10182 "PrintCLike.cpp"
  append(L"W");
                                                            #line 5825 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isScala())
                                                                  {
                                                            #line 10188 "PrintCLike.cpp"
  append(L"er");
                                                            #line 5828 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 10192 "PrintCLike.cpp"
  append(L"(tokenSetId)");
                                                            #line 5829 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 10196 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5831 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 10201 "PrintCLike.cpp"
  append(L"b");
                                                            #line 5832 "PrintCLike.cpp.template"
                                                                  print(kAsString);
                                                            #line 10205 "PrintCLike.cpp"
  append(L" = ");
                                                            #line 5833 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 10209 "PrintCLike.cpp"
  append(L"begin");
                                                            #line 5834 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                            #line 10213 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5836 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 10218 "PrintCLike.cpp"
  append(L"e");
                                                            #line 5837 "PrintCLike.cpp.template"
                                                                  print(kAsString);
                                                            #line 10222 "PrintCLike.cpp"
  append(L" = ");
                                                            #line 5838 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 10226 "PrintCLike.cpp"
  append(L"end");
                                                            #line 5839 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                  print(rightBrace());
                                                                  if (unlimitedLookahead)
                                                                  {
                                                                    if (k >= 2)
                                                                    {
                                                            #line 10235 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5846 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 10239 "PrintCLike.cpp"
  append(L"lk = prefix + ");
                                                            #line 5847 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 10243 "PrintCLike.cpp"
  append(L"l");
                                                            #line 5848 "PrintCLike.cpp.template"
                                                                      print(kAsString);
                                                                      print(semicolon());
                                                                    }
                                                                  }
                                                                  else
                                                                  {
                                                                    if (k == 2)
                                                                    {
                                                            #line 10254 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5857 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 10258 "PrintCLike.cpp"
  append(L"lk = (");
                                                            #line 5858 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 10262 "PrintCLike.cpp"
  append(L"l2 << ");
                                                            #line 5859 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>(grammar->tokenSequenceFactory->tokenBits()));
                                                            #line 10266 "PrintCLike.cpp"
  append(L") | ");
                                                            #line 5860 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 10270 "PrintCLike.cpp"
  append(L"l1");
                                                            #line 5861 "PrintCLike.cpp.template"
                                                                      print(semicolon());
                                                                    }
                                                                    else if (k > 2)
                                                                    {
                                                            #line 10277 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5866 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 10281 "PrintCLike.cpp"
  append(L"lk |= ");
                                                            #line 5867 "PrintCLike.cpp.template"
                                                                      print(thiz());
                                                            #line 10285 "PrintCLike.cpp"
  append(L"l");
                                                            #line 5868 "PrintCLike.cpp.template"
                                                                      print(kAsString);
                                                            #line 10289 "PrintCLike.cpp"
  append(L" << ");
                                                            #line 5869 "PrintCLike.cpp.template"
                                                                      print(format.toString<wchar_t>((k - 1) * grammar->tokenSequenceFactory->tokenBits()));
                                                                      print(semicolon());
                                                                    }
                                                                  }
                                                                  decreaseIndent();
                                                                  print(rightBrace());
                                                            #line 10298 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5876 "PrintCLike.cpp.template"
                                                                  if (! isGo())
                                                                    decreaseIndent();
                                                                  if (grammar->tables && k + 1 >= grammar->tables)
                                                                  {
                                                                    break;
                                                                  }
                                                                }
                                                              }
                                                            }

                                                            void PrintCLike::printInitializer()
                                                            {
                                                              Trace("PrintCLike::printInitializer");

                                                              if (! isGo())
                                                                increaseIndent();
                                                              if (! useGlr)
                                                              {
                                                                const wchar_t *type = isJava()
                                                                                    ? (codepoints ? L"int[] " : L"CharSequence ")
                                                                                    : isHaxe()
                                                                                    ? L"Bytes "
                                                                                    : stringType();
                                                                openMethod(type, L"", L"getInput", L"", true);
                                                                print(leftBrace());
                                                            #line 10326 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return ");
                                                            #line 5902 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                                if (useGlr && (isCSharp() || isCpp() || isHaxe() || isScala() || isTypescript()))
                                                                {
                                                            #line 10333 "PrintCLike.cpp"
  append(L"parser");
                                                            #line 5905 "PrintCLike.cpp.template"
                                                                  print(arrow());
                                                                }
                                                            #line 10338 "PrintCLike.cpp"
  append(L"input");
                                                            #line 5907 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                print(rightBrace());
                                                                if (isJavascript())
                                                                {
                                                            #line 10345 "PrintCLike.cpp"
  append(L";");
                                                            #line 5911 "PrintCLike.cpp.template"
                                                                }
                                                            #line 10349 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5913 "PrintCLike.cpp.template"
                                                                openMethod(intType(), L"", L"getTokenOffset", L"", true);
                                                                print(leftBrace());
                                                            #line 10354 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return ");
                                                            #line 5916 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 10359 "PrintCLike.cpp"
  append(L"b0");
                                                            #line 5917 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                print(rightBrace());
                                                                if (isJavascript())
                                                                {
                                                            #line 10366 "PrintCLike.cpp"
  append(L";");
                                                            #line 5921 "PrintCLike.cpp.template"
                                                                }
                                                            #line 10370 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5923 "PrintCLike.cpp.template"
                                                                openMethod(intType(), L"", L"getTokenEnd", L"", true);
                                                                print(leftBrace());
                                                            #line 10375 "PrintCLike.cpp"
  append(L"\n");
  append(L"  return ");
                                                            #line 5926 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 10380 "PrintCLike.cpp"
  append(L"e0");
                                                            #line 5927 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                print(rightBrace());
                                                                if (isJavascript())
                                                                {
                                                            #line 10387 "PrintCLike.cpp"
  append(L";");
                                                            #line 5931 "PrintCLike.cpp.template"
                                                                }
                                                            #line 10391 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5933 "PrintCLike.cpp.template"
                                                              }
                                                              if (isJavascript())
                                                              {
                                                                if (useGlr)
                                                                {
                                                            #line 10399 "PrintCLike.cpp"
  append(L"\n");
  append(L"this.reset = function");
                                                            #line 5939 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 10406 "PrintCLike.cpp"
  append(L"\n");
  append(L"function reset");
                                                            #line 5943 "PrintCLike.cpp.template"
                                                                }
                                                            #line 10411 "PrintCLike.cpp"
  append(L"(l, b, e)\n");
  append(L"{");
                                                            #line 5945 "PrintCLike.cpp.template"
                                                              }
                                                              else if (isTypescript())
                                                              {
                                                            #line 10418 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 5949 "PrintCLike.cpp.template"
                                                                if (! performanceTest && ! useGlr)
                                                                {
                                                            #line 10423 "PrintCLike.cpp"
  append(L"private ");
                                                            #line 5951 "PrintCLike.cpp.template"
                                                                }
                                                            #line 10427 "PrintCLike.cpp"
  append(L"reset(l: number, b: number, e: number)\n");
  append(L"{");
                                                            #line 5953 "PrintCLike.cpp.template"
                                                              }
                                                              else if (isHaxe())
                                                              {
                                                            #line 10434 "PrintCLike.cpp"
  append(L"\n");
  append(L"public function reset(l, b, e)\n");
  append(L"{");
                                                            #line 5958 "PrintCLike.cpp.template"
                                                              }
                                                              else
                                                              {
                                                                openMethod(voidType(), isJava() ? L"final " : L"", L"reset", L"int l, int b, int e", false, useGlr ? L"ParsingThread" : className.c_str());
                                                                print(leftBrace());
                                                              }
                                                            #line 10445 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5965 "PrintCLike.cpp.template"
                                                              if (! isPython() && ! isScala())
                                                              {
                                                            #line 10451 "PrintCLike.cpp"
  append(L"        ");
                                                            #line 5967 "PrintCLike.cpp.template"
                                                                print(wcslen(thiz()), L" ");
                                                              }
                                                              print(thiz());
                                                            #line 10457 "PrintCLike.cpp"
  append(L"b0 = b; ");
                                                            #line 5970 "PrintCLike.cpp.template"
                                                              print(thiz());
                                                            #line 10461 "PrintCLike.cpp"
  append(L"e0 = b");
                                                            #line 5971 "PrintCLike.cpp.template"
                                                              print(semicolon());
                                                            #line 10465 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5973 "PrintCLike.cpp.template"
                                                              print(thiz());
                                                            #line 10470 "PrintCLike.cpp"
  append(L"l1 = l; ");
                                                            #line 5974 "PrintCLike.cpp.template"
                                                              print(thiz());
                                                            #line 10474 "PrintCLike.cpp"
  append(L"b1 = b; ");
                                                            #line 5975 "PrintCLike.cpp.template"
                                                              print(thiz());
                                                            #line 10478 "PrintCLike.cpp"
  append(L"e1 = e");
                                                            #line 5976 "PrintCLike.cpp.template"
                                                              print(semicolon());
                                                              for (size_t k = 2; k <= grammar->k; ++k)
                                                              {
                                                            #line 10484 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5980 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 10489 "PrintCLike.cpp"
  append(L"l");
                                                            #line 5981 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                            #line 10493 "PrintCLike.cpp"
  append(L" = 0; ");
                                                            #line 5982 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 10497 "PrintCLike.cpp"
  append(L"b");
                                                            #line 5983 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                            #line 10501 "PrintCLike.cpp"
  append(L" = 0; ");
                                                            #line 5984 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 10505 "PrintCLike.cpp"
  append(L"e");
                                                            #line 5985 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(k));
                                                            #line 10509 "PrintCLike.cpp"
  append(L" = 0");
                                                            #line 5986 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                              }
                                                            #line 10514 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5989 "PrintCLike.cpp.template"
                                                              print(thiz());
                                                            #line 10519 "PrintCLike.cpp"
  append(L"end = e");
                                                            #line 5990 "PrintCLike.cpp.template"
                                                              print(semicolon());
                                                              if (hasBacktracking)
                                                              {
                                                            #line 10525 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 5994 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 10530 "PrintCLike.cpp"
  append(L"ex = -1");
                                                            #line 5995 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                if (memoization)
                                                                {
                                                                  if (isJavascript() || isTypescript())
                                                                  {
                                                            #line 10538 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 6001 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                            #line 10543 "PrintCLike.cpp"
  append(L"memo = {};");
                                                            #line 6002 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isCSharp())
                                                                  {
                                                            #line 10549 "PrintCLike.cpp"
  append(L"\n");
  append(L"  memo.Clear();");
                                                            #line 6006 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isScala())
                                                                  {
                                                            #line 10556 "PrintCLike.cpp"
  append(L"\n");
  append(L"  memo.clear()");
                                                            #line 6010 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isHaxe())
                                                                  {
                                                            #line 10563 "PrintCLike.cpp"
  append(L"\n");
  append(L"  memo = new Map();");
                                                            #line 6014 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isGo())
                                                                  {
                                                            #line 10570 "PrintCLike.cpp"
  append(L"\n");
  append(L"  this.memo = make(map[int]int)");
                                                            #line 6018 "PrintCLike.cpp.template"
                                                                  }
                                                                  else if (isPython())
                                                                  {
                                                            #line 10577 "PrintCLike.cpp"
  append(L"\n");
  append(L"  self.memo = {}");
                                                            #line 6022 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 10584 "PrintCLike.cpp"
  append(L"\n");
  append(L"  memo.clear();");
                                                            #line 6026 "PrintCLike.cpp.template"
                                                                  }
                                                                }
                                                                if (grammar->noThrow)
                                                                {
                                                            #line 10592 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 6031 "PrintCLike.cpp.template"
                                                                  print(thiz());
                                                            #line 10597 "PrintCLike.cpp"
  append(L"viable = ");
                                                            #line 6032 "PrintCLike.cpp.template"
                                                                  if (isPython())
                                                                  {
                                                            #line 10602 "PrintCLike.cpp"
  append(L"T");
                                                            #line 6034 "PrintCLike.cpp.template"
                                                                  }
                                                                  else
                                                                  {
                                                            #line 10608 "PrintCLike.cpp"
  append(L"t");
                                                            #line 6037 "PrintCLike.cpp.template"
                                                                  }
                                                            #line 10612 "PrintCLike.cpp"
  append(L"rue");
                                                            #line 6038 "PrintCLike.cpp.template"
                                                                  print(semicolon());
                                                                }
                                                              }
                                                              if (tree && ! useGlr)
                                                              {
                                                            #line 10620 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 6044 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 10625 "PrintCLike.cpp"
  append(L"eventHandler");
                                                            #line 6045 "PrintCLike.cpp.template"
                                                                if (isTypescript() && isLrParser) print(L"!");
                                                                print(arrow());
                                                                if (isGo())
                                                                {
                                                            #line 10632 "PrintCLike.cpp"
  append(L"R");
                                                            #line 6049 "PrintCLike.cpp.template"
                                                                }
                                                                else
                                                                {
                                                            #line 10638 "PrintCLike.cpp"
  append(L"r");
                                                            #line 6052 "PrintCLike.cpp.template"
                                                                }
                                                            #line 10642 "PrintCLike.cpp"
  append(L"eset(");
                                                            #line 6053 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 10646 "PrintCLike.cpp"
  append(L"input)");
                                                            #line 6054 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                              }
                                                              if (useGlr)
                                                              {
                                                            #line 10653 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 6059 "PrintCLike.cpp.template"
                                                                if (isCSharp() || isCpp() || isHaxe() || isScala() || isTypescript() || isGo())
                                                                {
                                                                  print(thiz());
                                                            #line 10660 "PrintCLike.cpp"
  append(L"parser");
                                                            #line 6062 "PrintCLike.cpp.template"
                                                                  print(arrow());
                                                                }
                                                            #line 10665 "PrintCLike.cpp"
  append(L"maxId = 0");
                                                            #line 6064 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 10669 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 6066 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 10674 "PrintCLike.cpp"
  append(L"id = ");
                                                            #line 6067 "PrintCLike.cpp.template"
                                                                if (isCSharp() || isCpp() || isHaxe() || isScala() || isTypescript() || isGo())
                                                                {
                                                                  print(thiz());
                                                            #line 10680 "PrintCLike.cpp"
  append(L"parser");
                                                            #line 6070 "PrintCLike.cpp.template"
                                                                  print(arrow());
                                                                }
                                                            #line 10685 "PrintCLike.cpp"
  append(L"maxId");
                                                            #line 6072 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                              }
                                                              print(rightBrace());
                                                              if (isJavascript() && useGlr)
                                                              {
                                                            #line 10693 "PrintCLike.cpp"
  append(L";");
                                                            #line 6077 "PrintCLike.cpp.template"
                                                              }
                                                            #line 10697 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 6079 "PrintCLike.cpp.template"
                                                              if (useGlr || isJavascript() || isTypescript() || isHaxe() || isGo() || isPython())
                                                              {
                                                              }
                                                              else
                                                              {
                                                                openMethod(voidType(), L"", L"reset", L"");
                                                                print(leftBrace());
                                                            #line 10707 "PrintCLike.cpp"
  append(L"\n");
  append(L"  reset(0, 0, 0)");
                                                            #line 6087 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                print(rightBrace());
                                                            #line 10713 "PrintCLike.cpp"
  append(L"\n");
                                                            #line 6090 "PrintCLike.cpp.template"
                                                              }
                                                              if (! isGo())
                                                                decreaseIndent();
                                                              // end of reset()
                                                            }

                                                            void PrintCLike::printASICall(Node *node)
                                                            {
                                                              Trace("PrintCLike::printASICall");

                                                              if (node->automaticSemicolonInsertion)
                                                              {
                                                                lineBuffer.clear();
                                                                Production *p = grammar->stringByName.byStringValue(L";");
                                                                Token::Code semicolonToken = p == 0 ? -1 : p->tokenCode;
                                                                TokenSequenceSet tss;
                                                                switch (node->automaticSemicolonInsertion)
                                                                {
                                                                case PLUSPLUS:
                                                                case MINUSMINUS:
                                                                  {
                                                                    p = grammar->stringByName.byStringValue(L"++");
                                                                    Token::Code plusplus = p == 0 ? -1 : p->tokenCode;
                                                                    p = grammar->stringByName.byStringValue(L"--");
                                                                    Token::Code minusminus = p == 0 ? -1 : p->tokenCode;
                                                            #line 10741 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 6116 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                            #line 10746 "PrintCLike.cpp"
  append(L"(");
                                                            #line 6117 "PrintCLike.cpp.template"
                                                                    print(thiz());
                                                                    print(token());
                                                            #line 10751 "PrintCLike.cpp"
  append(L" == ");
                                                            #line 6119 "PrintCLike.cpp.template"
                                                                    print(format.toString<wchar_t>(grammar->externalTokenCode[plusplus]));
                                                                    if (isPython())
                                                                    {
                                                            #line 10757 "PrintCLike.cpp"
  append(L" or ");
                                                            #line 6122 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 10763 "PrintCLike.cpp"
  append(L" || ");
                                                            #line 6125 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(thiz());
                                                                    print(token());
                                                            #line 10769 "PrintCLike.cpp"
  append(L" == ");
                                                            #line 6128 "PrintCLike.cpp.template"
                                                                    print(format.toString<wchar_t>(grammar->externalTokenCode[minusminus]));
                                                            #line 10773 "PrintCLike.cpp"
  append(L")");
                                                            #line 6129 "PrintCLike.cpp.template"
                                                                    if (isPython())
                                                                    {
                                                            #line 10778 "PrintCLike.cpp"
  append(L" and ");
                                                            #line 6131 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 10784 "PrintCLike.cpp"
  append(L" && ");
                                                            #line 6134 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(thiz());
                                                            #line 10789 "PrintCLike.cpp"
  append(L"followsLineTerminator");
                                                            #line 6136 "PrintCLike.cpp.template"
                                                                    if (! isScala())
                                                                    {
                                                            #line 10794 "PrintCLike.cpp"
  append(L"()");
                                                            #line 6138 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(ifRightParen());
                                                                    tss.insert(grammar->tokenSequence(plusplus));
                                                                    tss.insert(grammar->tokenSequence(minusminus));
                                                                  }
                                                                  break;
                                                                case CONTINUE:
                                                                case BREAK:
                                                                case RETURN:
                                                                case THROW:
                                                                  {
                                                            #line 10808 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 6150 "PrintCLike.cpp.template"
                                                                    print(ifLeftParen());
                                                                    print(thiz());
                                                                    print(token());
                                                            #line 10815 "PrintCLike.cpp"
  append(L" != ");
                                                            #line 6153 "PrintCLike.cpp.template"
                                                                    print(format.toString<wchar_t>(grammar->externalTokenCode[semicolonToken]));
                                                                    if (isPython())
                                                                    {
                                                            #line 10821 "PrintCLike.cpp"
  append(L" and ");
                                                            #line 6156 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 10827 "PrintCLike.cpp"
  append(L" && ");
                                                            #line 6159 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(thiz());
                                                                    print(token());
                                                            #line 10833 "PrintCLike.cpp"
  append(L" >= 0");
                                                            #line 6162 "PrintCLike.cpp.template"
                                                                    if (isPython())
                                                                    {
                                                            #line 10838 "PrintCLike.cpp"
  append(L" and ");
                                                            #line 6164 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 10844 "PrintCLike.cpp"
  append(L" && ");
                                                            #line 6167 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(thiz());
                                                            #line 10849 "PrintCLike.cpp"
  append(L"followsLineTerminator");
                                                            #line 6169 "PrintCLike.cpp.template"
                                                                    if (! isScala())
                                                                    {
                                                            #line 10854 "PrintCLike.cpp"
  append(L"()");
                                                            #line 6171 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(ifRightParen());
                                                                    tss.insert(grammar->tokenSequence(semicolonToken));
                                                                  }
                                                                  break;
                                                                case SEMICOLON:
                                                                  {
                                                                    const bool afterRbrace = false;
                                                                    p = grammar->terminalByName.byNodeType(EndOfFile().getNodeType());
                                                                    Token::Code eof = p == 0 ? -1 : p->tokenCode;
                                                                    p = grammar->stringByName.byStringValue(L"}");
                                                                    Token::Code rbrace = p == 0 ? -1 : p->tokenCode;
                                                            #line 10869 "PrintCLike.cpp"
  append(L"\n");
  append(L"if ");
                                                            #line 6184 "PrintCLike.cpp.template"
                                                                    print(isPython() ? L"(" : ifLeftParen());
                                                                    print(thiz());
                                                                    print(token());
                                                            #line 10876 "PrintCLike.cpp"
  append(L" == ");
                                                            #line 6187 "PrintCLike.cpp.template"
                                                                    print(format.toString<wchar_t>(grammar->externalTokenCode[rbrace]));
                                                                    if (isPython())
                                                                    {
                                                            #line 10882 "PrintCLike.cpp"
  append(L" or");
                                                            #line 6190 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (isGo())
                                                                    {
                                                            #line 10888 "PrintCLike.cpp"
  append(L" ||");
                                                            #line 6193 "PrintCLike.cpp.template"
                                                                    }
                                                                    printCodeSequenceAnnotation(grammar->tokenSequence(rbrace));
                                                                    if (isGo() || isPython())
                                                                    {
                                                            #line 10895 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 6198 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 10902 "PrintCLike.cpp"
  append(L"\n");
  append(L" || ");
                                                            #line 6202 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(thiz());
                                                                    print(token());
                                                            #line 10909 "PrintCLike.cpp"
  append(L" == ");
                                                            #line 6205 "PrintCLike.cpp.template"
                                                                    print(format.toString<wchar_t>(grammar->externalTokenCode[eof]));
                                                                    if (isPython())
                                                                    {
                                                            #line 10915 "PrintCLike.cpp"
  append(L" or");
                                                            #line 6208 "PrintCLike.cpp.template"
                                                                    }
                                                                    else if (isGo())
                                                                    {
                                                            #line 10921 "PrintCLike.cpp"
  append(L" ||");
                                                            #line 6211 "PrintCLike.cpp.template"
                                                                    }
                                                                    printCodeSequenceAnnotation(grammar->tokenSequence(eof));
                                                                    if (isGo() || isPython())
                                                                    {
                                                            #line 10928 "PrintCLike.cpp"
  append(L"\n");
  append(L"    ");
                                                            #line 6216 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 10935 "PrintCLike.cpp"
  append(L"\n");
  append(L" || ");
                                                            #line 6220 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(thiz());
                                                                    print(token());
                                                            #line 10942 "PrintCLike.cpp"
  append(L" != ");
                                                            #line 6223 "PrintCLike.cpp.template"
                                                                    print(format.toString<wchar_t>(grammar->externalTokenCode[semicolonToken]));
                                                                    if (isPython())
                                                                    {
                                                            #line 10948 "PrintCLike.cpp"
  append(L" and ");
                                                            #line 6226 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 10954 "PrintCLike.cpp"
  append(L" && ");
                                                            #line 6229 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(thiz());
                                                                    print(token());
                                                            #line 10960 "PrintCLike.cpp"
  append(L" >= 0");
                                                            #line 6232 "PrintCLike.cpp.template"
                                                                    if (isPython())
                                                                    {
                                                            #line 10965 "PrintCLike.cpp"
  append(L" and ");
                                                            #line 6234 "PrintCLike.cpp.template"
                                                                    }
                                                                    else
                                                                    {
                                                            #line 10971 "PrintCLike.cpp"
  append(L" && ");
                                                            #line 6237 "PrintCLike.cpp.template"
                                                                    }
                                                                    if (afterRbrace)
                                                                    {
                                                            #line 10977 "PrintCLike.cpp"
  append(L"(");
                                                            #line 6240 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(thiz());
                                                            #line 10982 "PrintCLike.cpp"
  append(L"followsLineTerminator");
                                                            #line 6242 "PrintCLike.cpp.template"
                                                                    if (! isScala())
                                                                    {
                                                            #line 10987 "PrintCLike.cpp"
  append(L"()");
                                                            #line 6244 "PrintCLike.cpp.template"
                                                                    }
                                                                    if (afterRbrace)
                                                                    {
                                                                      if (isPython())
                                                                      {
                                                            #line 10995 "PrintCLike.cpp"
  append(L" || ");
                                                            #line 6249 "PrintCLike.cpp.template"
                                                                      }
                                                                      else
                                                                      {
                                                            #line 11001 "PrintCLike.cpp"
  append(L" or ");
                                                            #line 6252 "PrintCLike.cpp.template"
                                                                      }
                                                                      if (isCpp() || isCSharp() || isPython() || (isJava() && codepoints))
                                                                      {
                                                                        print(thiz());
                                                            #line 11008 "PrintCLike.cpp"
  append(L"input[");
                                                            #line 6256 "PrintCLike.cpp.template"
                                                                        print(thiz());
                                                            #line 11012 "PrintCLike.cpp"
  append(L"b0]");
                                                            #line 6257 "PrintCLike.cpp.template"
                                                                      }
                                                                      else
                                                                      {
                                                                        print(thiz());
                                                            #line 11019 "PrintCLike.cpp"
  append(L"input.char");
                                                            #line 6261 "PrintCLike.cpp.template"
                                                                        if (isTypescript() || isJavascript() || isHaxe())
                                                                        {
                                                            #line 11024 "PrintCLike.cpp"
  append(L"Code");
                                                            #line 6263 "PrintCLike.cpp.template"
                                                                        }
                                                            #line 11028 "PrintCLike.cpp"
  append(L"At(");
                                                            #line 6264 "PrintCLike.cpp.template"
                                                                        print(thiz());
                                                            #line 11032 "PrintCLike.cpp"
  append(L"b0)");
                                                            #line 6266 "PrintCLike.cpp.template"
                                                                      }
                                                            #line 11036 "PrintCLike.cpp"
  append(L" == 0x7D)");
                                                            #line 6267 "PrintCLike.cpp.template"
                                                                    }
                                                                    print(isPython() ? L"):" : ifRightParen());
                                                                  }
                                                                  break;
                                                                default:
                                                                  internalerr();
                                                                }
                                                                print(isScala() || isGo() ? L" { ": L" ");
                                                                if (! tss.empty()) printCodeSequenceAnnotation(tss);
                                                                print(isScala() || isGo() || isPython() ? L"": L"\n{");
                                                            #line 11049 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 6278 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 11054 "PrintCLike.cpp"
  append(L"l1 = ");
                                                            #line 6279 "PrintCLike.cpp.template"
                                                                print(format.toString<wchar_t>(grammar->externalTokenCode[semicolonToken]));
                                                                print(semicolon());
                                                            #line 11059 "PrintCLike.cpp"
  append(L" ");
                                                            #line 6281 "PrintCLike.cpp.template"
                                                                printCodeSequenceAnnotation(grammar->tokenSequence(semicolonToken));
                                                            #line 11063 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 6283 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 11068 "PrintCLike.cpp"
  append(L"e1 = ");
                                                            #line 6284 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 11072 "PrintCLike.cpp"
  append(L"b1");
                                                            #line 6285 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                            #line 11076 "PrintCLike.cpp"
  append(L"\n");
  append(L"  ");
                                                            #line 6287 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 11081 "PrintCLike.cpp"
  append(L"end = ");
                                                            #line 6288 "PrintCLike.cpp.template"
                                                                print(thiz());
                                                            #line 11085 "PrintCLike.cpp"
  append(L"e1");
                                                            #line 6289 "PrintCLike.cpp.template"
                                                                print(semicolon());
                                                                print(rightBrace());
                                                              }
                                                            }

// End
