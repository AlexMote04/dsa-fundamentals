package comp26120;

import java.util.ArrayList;

public class dp_kp extends KnapSack {
    public dp_kp(String filename) {
	super(filename);
    }

    public ArrayList<Boolean> DP() {
	ArrayList<Integer> v = item_values;
	ArrayList<Integer> wv = item_weights;
	int n = Nitems;
	int W = Capacity;

	// Initialise the solution to an empty knapsack
	ArrayList<Boolean> solution = new ArrayList<Boolean>(Nitems+1);
	solution.add(null); // C implementation has null first object

	// the dynamic programming function for the knapsack problem
	// the code was adapted from p17 of http://www.es.ele.tue.nl/education/5MC10/solutions/knapsack.pdf

	// v array holds the values / profits / benefits of the items
	// wv array holds the sizes / weights of the items
	// n is the total number of items
	// W is the constraint (the weight capacity of the knapsack)
	// solution: a 1 in position n means pack item number n+1. A zero means do not pack it.

	ArrayList<ArrayList<Integer>> V = new ArrayList<ArrayList<Integer>>(n + 1);
	ArrayList<ArrayList<Boolean>> keep = new ArrayList<ArrayList<Boolean>>(n + 1);;// 2d arrays for use in the dynamic programming solution
	// keep[][] and V[][] are both of size (n+1)*(W+1)

	int i, w, K;

	// Initialise V and keep with null objects
	/* ADD CODE HERE */
 
	//  set the values of the zeroth row of the partial solutions table to zero
	/* ADD CODE HERE */


	// main dynamic programming loops , adding one item at a time and looping through weights from 0 to W
	/* ADD CODE HERE */


	// now discover which items were in the optimal solution
	/* ADD CODE HERE */

	return solution;


	
    }
    
    public static void main(String[] args) {
	dp_kp knapsack = new dp_kp(args[0]);

	ArrayList<Boolean> solution = knapsack.DP();
	knapsack.check_evaluate_and_print_sol(solution);
    }
}
