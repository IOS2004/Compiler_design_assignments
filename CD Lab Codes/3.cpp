#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <map>
#include <queue>
#include <algorithm>
#include <sstream>

using namespace std;

set<string> set_union(const set<string> &a, const set<string> &b)
{
  set<string> result = a;
  result.insert(b.begin(), b.end());
  return result;
}

string set_to_string(const set<string> &s)
{
  string result = "";
  vector<string> sorted_elems(s.begin(), s.end());
  sort(sorted_elems.begin(), sorted_elems.end());
  for (const string &str : sorted_elems)
  {
    result += str;
  }
  return result;
}

void print_state_set(const set<string> &s)
{
  cout << "[";
  bool first = true;
  for (const string &state : s)
  {
    if (!first)
    {
      cout << ", ";
    }
    cout << state;
    first = false;
  }
  cout << "]";
}

int main()
{
  int num_states, num_transitions;

  cout << "No. of states : ";
  cin >> num_states;

  cout << "No. of transitions : ";
  cin >> num_transitions;
  cin.ignore(); // Consume the newline character left by cin

  vector<string> states(num_states);
  map<string, map<string, set<string>>> nfa_transitions;
  set<string> alphabet;

  for (int i = 0; i < num_states; ++i)
  {
    cout << "state name : ";
    getline(cin, states[i]);
    for (int j = 0; j < num_transitions; ++j)
    {
      string transition_symbol = to_string(j);
      alphabet.insert(transition_symbol);

      cout << "path : " << j << endl;
      cout << "Enter end state from state " << states[i] << " travelling through path " << j << " : " << endl;
      string end_states_str;
      getline(cin, end_states_str);

      if (!end_states_str.empty())
      {
        for (char c : end_states_str)
        {
          if (!isspace(c))
          {
            nfa_transitions[states[i]][transition_symbol].insert(string(1, c));
          }
        }
      }
    }
  }

  string final_nfa_state_str;
  cout << "Enter final state of NFA : ";
  cin >> final_nfa_state_str;

  cout << "\nPrinting NFA table :-" << endl;
  cout << "\t";
  for (int i = 0; i < num_transitions; ++i)
  {
    cout << i << "\t";
  }
  cout << endl;
  for (const string &state : states)
  {
    cout << state << "\t";
    for (int i = 0; i < num_transitions; ++i)
    {
      string symbol = to_string(i);
      if (nfa_transitions.count(state) && nfa_transitions[state].count(symbol))
      {
        print_state_set(nfa_transitions[state][symbol]);
        cout << "\t";
      }
      else
      {
        cout << "[]\t";
      }
    }
    cout << endl;
  }

  map<string, map<string, string>> dfa_transitions;
  map<string, set<string>> dfa_states;
  queue<string> unmarked_states;
  set<string> final_dfa_states;

  string start_state_name = states[0];
  set<string> initial_dfa_state_set = {start_state_name};
  string initial_dfa_state_name = set_to_string(initial_dfa_state_set);

  dfa_states[initial_dfa_state_name] = initial_dfa_state_set;
  unmarked_states.push(initial_dfa_state_name);

  vector<string> dfa_state_order;
  dfa_state_order.push_back(initial_dfa_state_name);

  while (!unmarked_states.empty())
  {
    string current_dfa_state_name = unmarked_states.front();
    unmarked_states.pop();

    set<string> current_nfa_states = dfa_states[current_dfa_state_name];

    for (const string &symbol : alphabet)
    {
      set<string> next_nfa_states;
      for (const string &nfa_state : current_nfa_states)
      {
        if (nfa_transitions.count(nfa_state) && nfa_transitions[nfa_state].count(symbol))
        {
          next_nfa_states = set_union(next_nfa_states, nfa_transitions[nfa_state][symbol]);
        }
      }

      if (!next_nfa_states.empty())
      {
        string next_dfa_state_name = set_to_string(next_nfa_states);
        if (dfa_states.find(next_dfa_state_name) == dfa_states.end())
        {
          dfa_states[next_dfa_state_name] = next_nfa_states;
          unmarked_states.push(next_dfa_state_name);
          dfa_state_order.push_back(next_dfa_state_name);
        }
        dfa_transitions[current_dfa_state_name][symbol] = next_dfa_state_name;
      }
    }
  }

  for (const auto &pair : dfa_states)
  {
    const set<string> &nfa_state_set = pair.second;
    for (char final_char : final_nfa_state_str)
    {
      if (nfa_state_set.count(string(1, final_char)))
      {
        final_dfa_states.insert(pair.first);
        break;
      }
    }
  }

  cout << "\nOUTPUT :" << endl;
  cout << "DFA :-" << endl;
  cout << "{";
  bool first_state = true;
  for (const string &state_name : dfa_state_order)
  {
    if (dfa_transitions.find(state_name) == dfa_transitions.end())
      continue;

    if (!first_state)
      cout << ", ";
    cout << "'" << state_name << "': {";
    bool first_trans = true;
    for (const auto &trans_pair : dfa_transitions[state_name])
    {
      if (!first_trans)
        cout << ", ";
      cout << "'" << trans_pair.first << "': '" << trans_pair.second << "'";
      first_trans = false;
    }
    cout << "}";
    first_state = false;
  }
  cout << "}" << endl;

  cout << "Printing DFA table :-" << endl;
  cout << "\t";
  for (const string &symbol : alphabet)
  {
    cout << symbol << "\t";
  }
  cout << endl;

  for (const string &state_name : dfa_state_order)
  {
    cout << state_name << "\t";
    for (const string &symbol : alphabet)
    {
      if (dfa_transitions.count(state_name) && dfa_transitions[state_name].count(symbol))
      {
        cout << dfa_transitions[state_name][symbol] << "\t";
      }
      else
      {
        cout << "-\t";
      }
    }
    cout << endl;
  }

  cout << "Final states of the DFA are : [";
  bool first = true;
  vector<string> sorted_final(final_dfa_states.begin(), final_dfa_states.end());
  sort(sorted_final.begin(), sorted_final.end());
  for (const string &state : sorted_final)
  {
    if (!first)
      cout << ", ";
    cout << "'" << state << "'";
    first = false;
  }
  cout << "]" << endl;

  cout << "\nRESULT :" << endl;
  cout << "The given NFA was converted to a DFA using C++ successfully." << endl;

  return 0;
}
