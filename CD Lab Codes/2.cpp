
#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <map>
#include <utility>
#include <algorithm>
#include <cctype>
using namespace std;

int state_counter = 0;

int get_new_state()
{
  return state_counter++;
}

struct NFA
{
  int start_state;
  int final_state;
  map<pair<int, char>, vector<int>> transitions;
};

string insert_concat(const string &regex)
{
  string output = "";
  for (size_t i = 0; i < regex.length(); ++i)
  {
    output += regex[i];
    if (i + 1 < regex.length())
    {
      char char1 = regex[i];
      char char2 = regex[i + 1];

      bool is_char1_operand = isalnum(char1) || char1 == ')' || char1 == '*';
      bool is_char2_operand = isalnum(char2) || char2 == '(';

      if (is_char1_operand && is_char2_operand)
      {
        output += '.';
      }
    }
  }
  return output;
}

string infix_to_postfix(const string &regex)
{
  string processed_regex = insert_concat(regex);
  map<char, int> precedence;
  precedence['|'] = 1;
  precedence['+'] = 1;
  precedence['.'] = 2;
  precedence['*'] = 3;

  string postfix = "";
  stack<char> op_stack;

  for (char c : processed_regex)
  {
    if (isalnum(c))
    {
      postfix += c;
    }
    else if (c == '(')
    {
      op_stack.push(c);
    }
    else if (c == ')')
    {
      while (!op_stack.empty() && op_stack.top() != '(')
      {
        postfix += op_stack.top();
        op_stack.pop();
      }
      op_stack.pop();
    }
    else
    {
      while (!op_stack.empty() && op_stack.top() != '(' &&
             precedence.count(op_stack.top()) &&
             precedence[op_stack.top()] >= precedence[c])
      {
        postfix += op_stack.top();
        op_stack.pop();
      }
      op_stack.push(c);
    }
  }

  while (!op_stack.empty())
  {
    postfix += op_stack.top();
    op_stack.pop();
  }

  return postfix;
}

NFA postfix_to_nfa(const string &postfix)
{
  stack<NFA> nfa_stack;

  for (char c : postfix)
  {
    if (isalnum(c))
    {
      NFA nfa;
      nfa.start_state = get_new_state();
      nfa.final_state = get_new_state();
      nfa.transitions[{nfa.start_state, c}].push_back(nfa.final_state);
      nfa_stack.push(nfa);
    }
    else if (c == '*')
    {
      NFA nfa = nfa_stack.top();
      nfa_stack.pop();

      NFA star_nfa;
      star_nfa.start_state = get_new_state();
      star_nfa.final_state = get_new_state();
      star_nfa.transitions = nfa.transitions;

      star_nfa.transitions[{star_nfa.start_state, 'e'}].push_back(nfa.start_state);
      star_nfa.transitions[{star_nfa.start_state, 'e'}].push_back(star_nfa.final_state);
      star_nfa.transitions[{nfa.final_state, 'e'}].push_back(nfa.start_state);
      star_nfa.transitions[{nfa.final_state, 'e'}].push_back(star_nfa.final_state);

      nfa_stack.push(star_nfa);
    }
    else if (c == '.')
    {
      NFA nfa2 = nfa_stack.top();
      nfa_stack.pop();
      NFA nfa1 = nfa_stack.top();
      nfa_stack.pop();

      NFA concat_nfa;
      concat_nfa.start_state = nfa1.start_state;
      concat_nfa.final_state = nfa2.final_state;

      concat_nfa.transitions = nfa1.transitions;
      concat_nfa.transitions.insert(nfa2.transitions.begin(), nfa2.transitions.end());

      concat_nfa.transitions[{nfa1.final_state, 'e'}].push_back(nfa2.start_state);

      nfa_stack.push(concat_nfa);
    }
    else if (c == '|' || c == '+')
    {
      NFA nfa2 = nfa_stack.top();
      nfa_stack.pop();
      NFA nfa1 = nfa_stack.top();
      nfa_stack.pop();

      NFA union_nfa;
      union_nfa.start_state = get_new_state();
      union_nfa.final_state = get_new_state();

      union_nfa.transitions = nfa1.transitions;
      union_nfa.transitions.insert(nfa2.transitions.begin(), nfa2.transitions.end());

      union_nfa.transitions[{union_nfa.start_state, 'e'}].push_back(nfa1.start_state);
      union_nfa.transitions[{union_nfa.start_state, 'e'}].push_back(nfa2.start_state);
      union_nfa.transitions[{nfa1.final_state, 'e'}].push_back(union_nfa.final_state);
      union_nfa.transitions[{nfa2.final_state, 'e'}].push_back(union_nfa.final_state);

      nfa_stack.push(union_nfa);
    }
  }

  return nfa_stack.top();
}

struct TransitionComparator
{
  bool operator()(const pair<int, char> &a, const pair<int, char> &b) const
  {
    if (a.first != b.first)
    {
      return a.first < b.first;
    }
    return a.second < b.second;
  }
};

void display_nfa(const NFA &nfa)
{
  cout << "Transition function:" << endl;

  map<pair<int, char>, vector<int>, TransitionComparator> sorted_transitions(
      nfa.transitions.begin(), nfa.transitions.end());

  for (const auto &trans_pair : sorted_transitions)
  {
    const auto &from_state_symbol = trans_pair.first;
    vector<int> to_states = trans_pair.second;

    sort(to_states.begin(), to_states.end());

    cout << "q[" << from_state_symbol.first << "," << from_state_symbol.second << "]-->";
    for (size_t i = 0; i < to_states.size(); ++i)
    {
      cout << to_states[i] << (i == to_states.size() - 1 ? "" : " & ");
    }
    cout << endl;
  }
  cout << "\nStart state: " << nfa.start_state << endl;
  cout << "Final state: " << nfa.final_state << endl;
}

int main()
{
  string regex;
  cout << "Enter a regular expression: ";
  cin >> regex;

  string postfix = infix_to_postfix(regex);
  cout << "Postfix notation: " << postfix << endl;

  NFA nfa = postfix_to_nfa(postfix);

  display_nfa(nfa);

  return 0;
}
