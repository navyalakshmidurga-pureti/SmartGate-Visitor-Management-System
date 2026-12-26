// Function declaration to initialize the visitor management system
void Visitor_Init(void);

// Function declaration to process visitor entry using the visitor ID
void Visitor_Entry(char *id);

// Function declaration to process visitor exit using the visitor ID
void Visitor_Exit(char *id);

// Function declaration to return the current number of visitors inside
int Get_Occupancy(void);
