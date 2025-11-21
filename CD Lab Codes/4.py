def eliminate_left_recursion():
    non_terminals = []
    productions = {}
    
    num_non_terminals = int(input("Enter number of non-terminals: "))

    print("Enter non-terminals one by one:")
    for i in range(num_non_terminals):
        nt = input(f"Non-terminal {i+1}: ").strip()
        non_terminals.append(nt)
    
    for nt in non_terminals:
        productions[nt] = []
    
    for nt in non_terminals:
        print(f"\nEnter '^' for null/epsilon")
        num_productions = int(input(f"Number of {nt} productions: "))
        
        print(f"One by one enter all {nt} productions")
        for i in range(num_productions):
            rhs = input(f"RHS of production {i+1}: ").strip()
            productions[nt].append(rhs)
    
    print("\nOriginal Grammar:")
    display_productions(productions)
    
    new_productions = {}
    new_non_terminals = non_terminals.copy()
    
    # Process each non-terminal
    for i, A in enumerate(non_terminals):
        # First, substitute all occurrences of previous non-terminals
        current_productions = productions[A].copy()
        
        # For each previous non-terminal Aj (j < i)
        for j in range(i):
            Aj = non_terminals[j]
            new_current_productions = []
            
            for production in current_productions:
                if production.startswith(Aj):
                    # Replace Aj with its productions
                    remaining = production[len(Aj):]
                    for aj_production in new_productions[Aj]:
                        if aj_production == '^':
                            new_current_productions.append(remaining if remaining else '^')
                        else:
                            new_current_productions.append(aj_production + remaining)
                else:
                    new_current_productions.append(production)
            
            current_productions = new_current_productions
        
        # Now eliminate direct left recursion
        alpha_productions = []  # A -> Aα (left recursive)
        beta_productions = []   # A -> β (non-left recursive)
        
        for production in current_productions:
            if production.startswith(A) and len(production) > len(A):
                # Left recursive production A -> Aα
                alpha = production[len(A):]
                alpha_productions.append(alpha)
            else:
                # Non-left recursive production A -> β
                beta_productions.append(production)
        
        if alpha_productions:
            # Left recursion exists, eliminate it
            A_prime = A + "'"
            new_non_terminals.append(A_prime)
            
            # A -> βA' for all β
            new_productions[A] = []
            for beta in beta_productions:
                if beta == '^': 
                    new_productions[A].append(A_prime)
                else:
                    new_productions[A].append(beta + A_prime)
            
            # A' -> αA' | ε for all α
            new_productions[A_prime] = []
            for alpha in alpha_productions:
                new_productions[A_prime].append(alpha + A_prime)
            new_productions[A_prime].append('^')
        else:
            # No left recursion
            new_productions[A] = current_productions
        
        # Update productions for next iteration
        productions[A] = new_productions[A]
        if A + "'" in new_productions:
            productions[A + "'"] = new_productions[A + "'"]
    
    print(f"\nNew set of non-terminals: {' '.join(new_non_terminals)}")
    print("\nNew set of productions:")
    display_productions(new_productions)

def display_productions(productions):
    for nt in productions:
        for production in productions[nt]:
            print(f"{nt} -> {production}")

def main():
    """Main function to run the program"""
    try:
        eliminate_left_recursion()
    except KeyboardInterrupt:
        print("\n\nProgram interrupted by user.")
    except Exception as e:
        print(f"\nAn error occurred: {e}")

if __name__ == "__main__":
    main()
