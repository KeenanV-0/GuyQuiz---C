#include <stdio.h> 
#include <stdlib.h>
#include <time.h> // Used to time user per question
#include <string.h>

#define maxGameQuestions 200 // Total Questions in Quiz game
#define roundQuestions 7 // Number of questions per genre and difficulty
#define bonusQuestions 1 // Number of Bonus Questions per genre and difficulty
#define questionLength 200 // Length of questions
#define optionLength 100 // Length of possible answers
#define maxOptions 4 // Options per question
#define maxLives 3 // Max lives for user

#define points 25 // Points if user gets normal question right
#define bonusPoints 40 // Points if user gets bonus question right

#define playerNameLength 50 // Length of Player Name
#define playerHistory  5 // Amount of last player details

void clear_input_buffer(){
    int ch;
    while((ch=getchar())!='\n'&&ch!=EOF);
}

// Different Difficulties
typedef enum { Easy=0, Medium, Hard } Difficulty;

// Topics Used
typedef enum Topic{
    genreHistory=0, genreGeography, genreFood, genreHolidays, genreLandmarks, genreSports, genreRandom
} Topic;

// Player History Info
typedef struct Player{
    char name[playerNameLength];
    int score;
    int remainingLives;
    Topic genre;
    Difficulty diff;
} Player;

// Leaderboard structure
typedef struct LeaderboardInfo{
    char name[playerNameLength];
    int  score;
} LeaderboardInfo;

// Question Structure
typedef struct Question
{
    char question[questionLength];
    char option[maxOptions][optionLength];
    int correct;       
    Topic topic;
    Difficulty difficulty;
    int isBonus; 
} Question; 

// Checks the amount of questions in the bank
static Question qbank[maxGameQuestions];
static int qcount = 0;

// Checks the amount of leaderboard entries
static LeaderboardInfo leaderboard[10];
static int lbCount = 0;

// Checks the amount of player's score
static int scoreHistory[playerHistory];
static int playerHistoryCount = 0;

// Format for questions to be placed
void addQuestion(const char *question, const char *a, const char *b, const char *c, const char *d, 
                int correct, Topic t, Difficulty diff, int bonus) {
                        if (qcount >= maxGameQuestions) return;
    Question *p = &qbank[qcount++];
    strncpy(p->question, question, optionLength-1);
    strncpy(p->option[0], a, optionLength-1);
    strncpy(p->option[1], b, optionLength-1);
    strncpy(p->option[2], c, optionLength-1);
    strncpy(p->option[3], d, optionLength-1);
    p->correct    = correct;
    p->topic      = t;
    p->difficulty = diff;
    p->isBonus    = bonus;
}

// Question storage for Game
void questionBank(void) {

    // History - Easy (Normal)
    addQuestion("From which country did Guyana gain independence?",
        "France","Netherlands","Spain","Britain",
        3, genreHistory, Easy, 0);

    addQuestion("When did Guyana gain independence?",
        "1962","1964","1966","1968",
        2, genreHistory, Easy, 0);

    addQuestion("Which group arrived in Guyana as indentured labourers after emancipation?",
        "Indians","Portuguese","Chinese","Dutch",
        0, genreHistory, Easy, 0);

    addQuestion("What was Guyana formerly known as?",
        "British Guyana","Dutch Guyana","British Guiana","Guiana Colony",
        2, genreHistory, Easy, 0);

    addQuestion("Which year did Guyana become a republic?",
        "1968","1970","1972","1975",
        1, genreHistory, Easy, 0);

    addQuestion("Who became Guyana's first Executive President?",
        "Cheddi Jagan","Forbes Burnham","Janet Jagan","Arthur Chung",
        1, genreHistory, Easy, 0);

    addQuestion("Which disputed territory remains a major issue involving Guyana?",
        "Essequibo","Berbice","Demerara","Corentyne",
        0, genreHistory, Easy, 0);

    // History - Easy (Bonus)
    addQuestion("Who was Guyana's first President after becoming a republic?",
        "Forbes Burnham","Cheddi Jagan","Arthur Chung","Desmond Hoyte",
        2, genreHistory, Easy, 1);

    // History - Medium (Normal)
    addQuestion("Which company controlled much of Guyana's sugar industry during colonial times?",
        "Bookers","Sandbach Parker","DEMBA","Sprostons",
        0, genreHistory, Medium, 0);

    addQuestion("What year did the Jonestown tragedy occur in Guyana?",
        "1975","1978","1981","1983",
        1, genreHistory, Medium, 0);

    addQuestion("Which political party did Forbes Burnham lead?",
        "PPP","PNC","WPA","UF",
        1, genreHistory, Medium, 0);

    addQuestion("What does PPP stand for in Guyanese politics?",
        "People's Progressive Party","People's Political Party","Progressive People's Party","Popular Progressive Party",
        0, genreHistory, Medium, 0);

    addQuestion("Which country colonised Guyana before Britain?",
        "France","Spain","Netherlands","Portugal",
        2, genreHistory, Medium, 0);

    addQuestion("What was the name of the 1763 slave rebellion led by Cuffy?",
        "Berbice Rebellion","Demerara Revolt","Essequibo Uprising","Corentyne War",
        0, genreHistory, Medium, 0);

    addQuestion("Cuffy is celebrated as a national hero. On which date is Youman Nabi observed?",
        "January 1","February 23","August 1","December 26",
        1, genreHistory, Medium, 0);

    // History - Medium (Bonus)
    addQuestion("Which year did the Demerara slave rebellion occur?",
        "1808","1823","1831","1838",
        1, genreHistory, Medium, 1);

    // History - Hard (Normal)
    addQuestion("What was the original Dutch name for the Essequibo colony?",
        "Stabroek","Fort Kyk-Over-Al","Fort Nassau","Fort Zeelandia",
        1, genreHistory, Hard, 0);

    addQuestion("Which treaty formally transferred Guyana from the Dutch to the British in 1814?",
        "Treaty of Paris","Treaty of Utrecht","Convention of London","Anglo-Dutch Treaty",
        2, genreHistory, Hard, 0);

    addQuestion("What year were East Indians first brought to Guyana as indentured labourers?",
        "1835","1838","1845","1850",
        2, genreHistory, Hard, 0);

    addQuestion("Which commission investigated the 1964 racial disturbances in Guyana?",
        "Wynn Parr Commission","Burnham Commission","Jagan Commission","Robertson Commission",
        0, genreHistory, Hard, 0);

    addQuestion("Who led the 1763 Berbice slave rebellion alongside Cuffy?",
        "Accabre","Atta","Quamina","Damon",
        1, genreHistory, Hard, 0);

    addQuestion("What was the colonial capital of Berbice?",
        "New Amsterdam","Springlands","Fort Nassau","Anna Regina",
        0, genreHistory, Hard, 0);

    addQuestion("Which year did British Guiana hold its first general election under universal adult suffrage?",
        "1947","1953","1957","1961",
        1, genreHistory, Hard, 0);

    // History - Hard (Bonus)
    addQuestion("What was the name of the Dutch plantation system used in colonial Guyana?",
        "Encomienda","Polder System","Hacienda","Plantation Belt",
        1, genreHistory, Hard, 1);

    // Geography - Easy (Normal)
    addQuestion("What is the capital city of Guyana?",
        "Linden","New Amsterdam","Georgetown","Bartica",
        2, genreGeography, Easy, 0);

    addQuestion("Guyana is located on which continent?",
        "Central America","Caribbean","Africa","South America",
        3, genreGeography, Easy, 0);

    addQuestion("Which ocean borders Guyana to the north?",
        "Pacific Ocean","Indian Ocean","Atlantic Ocean","Caribbean Sea",
        2, genreGeography, Easy, 0);

    addQuestion("Which country borders Guyana to the west?",
        "Brazil","Suriname","Venezuela","Colombia",
        2, genreGeography, Easy, 0);

    addQuestion("Which country borders Guyana to the east?",
        "Brazil","Suriname","Venezuela","Trinidad",
        1, genreGeography, Easy, 0);

    addQuestion("Which is the longest river in Guyana?",
        "Demerara","Berbice","Corentyne","Essequibo",
        3, genreGeography, Easy, 0);

    addQuestion("What is the main material used to build Guyana's sea defences?",
        "Brick","Concrete","Stone","Wood",
        1, genreGeography, Easy, 0);

    // Geography - Easy (Bonus)
    addQuestion("Which country borders Guyana to the south?",
        "Venezuela","Suriname","Brazil","Colombia",
        2, genreGeography, Easy, 1);

    // Geography - Medium (Normal)
    addQuestion("Which waterfall in Guyana is among the world's highest by total drop?",
        "Kaiteur Falls","Marshall Falls","Orinduik Falls","Amatuk Falls",
        0, genreGeography, Medium, 0);

    addQuestion("What is Guyana's second largest city?",
        "Bartica","Linden","New Amsterdam","Anna Regina",
        2, genreGeography, Medium, 0);

    addQuestion("Which region of Guyana is known as the Rupununi?",
        "Coastal Plain","Hilly Sand and Clay","Highland Interior","Savannah",
        3, genreGeography, Medium, 0);

    addQuestion("How many administrative regions does Guyana have?",
        "8","10","12","14",
        1, genreGeography, Medium, 0);

    addQuestion("Which river forms most of Guyana's border with Suriname?",
        "Berbice","Demerara","Corentyne","Essequibo",
        2, genreGeography, Medium, 0);

    addQuestion("What percentage of Guyana is covered by rainforest?",
        "50%","65%","80%","87%",
        3, genreGeography, Medium, 0);

    addQuestion("In which region is Kaieteur Falls located?",
        "Region 1","Region 7","Region 8","Region 9",
        1, genreGeography, Medium, 0);

    // Geography - Medium (Bonus)
    addQuestion("What is the name of the savannah region in southern Guyana?",
        "Berbice Savannah","Demerara Plains","Rupununi Savannah","Essequibo Flats",
        2, genreGeography, Medium, 1);

    // Geography - Hard (Normal)
    addQuestion("What is the approximate area of Guyana in square kilometres?",
        "114,000","175,000","215,000","83,000",
        2, genreGeography, Hard, 0);

    addQuestion("Which mountain is the highest peak in Guyana?",
        "Mount Ayanganna","Mount Roraima","Mount Wokomung","Mount Makarapan",
        1, genreGeography, Hard, 0);

    addQuestion("What is the name of the coastal plain where most Guyanese live?",
        "Rupununi Belt","Atlantic Shelf","Low Coastal Plain","Demerara Strip",
        2, genreGeography, Hard, 0);

    addQuestion("Which geological formation covers much of the interior of Guyana?",
        "Amazon Basin","Guiana Shield","Orinoco Delta","Caribbean Plate",
        1, genreGeography, Hard, 0);

    addQuestion("What is the name of Guyana's main deep-water seaport?",
        "Vreed-en-Hoop Port","Berbice Harbour","Linden Port","Demerara Harbour Bridge Port",
        3, genreGeography, Hard, 0);

    addQuestion("Which region in Guyana has the lowest population density?",
        "Region 1","Region 8","Region 9","Region 7",
        2, genreGeography, Hard, 0);

    addQuestion("At approximately how many metres does Kaieteur Falls drop in its main plunge?",
        "150m","226m","369m","512m",
        1, genreGeography, Hard, 0);

    // Geography - Hard (Bonus)
    addQuestion("What is the name of the large inland lake found in the Rupununi region?",
        "Lake Mainstay","Lake Capoey","Lake Amuku","Pirara Lake",
        3, genreGeography, Hard, 1);

    // Food - Easy (Normal)
    addQuestion("What is considered Guyana's national dish?",
        "Cook-up Rice","Metemgee","Pepperpot","Roti",
        2, genreFood, Easy, 0);

    addQuestion("Which ingredient gives pepperpot its distinctive dark colour and flavour?",
        "Molasses","Cassareep","Tamarind","Burnt sugar",
        1, genreFood, Easy, 0);

    addQuestion("What is the main grain used in cook-up rice?",
        "Barley","Wheat","Rice","Corn",
        2, genreFood, Easy, 0);

    addQuestion("Which bread is commonly eaten with curry in Guyana?",
        "Naan","Roti","Paratha","Pita",
        1, genreFood, Easy, 0);

    addQuestion("Metemgee is a dish made primarily with which ingredient?",
        "Yam and plantain","Breadfruit and saltfish","Ground provisions and coconut milk","Rice and peas",
        2, genreFood, Easy, 0);

    addQuestion("Which fruit is used to make the popular Guyanese drink mauby?",
        "Tamarind","Mauby bark","Sorrel","Passion fruit",
        1, genreFood, Easy, 0);

    addQuestion("What type of meat is traditionally used in pepperpot?",
        "Chicken","Fish","Pork","Beef and pork",
        3, genreFood, Easy, 0);

    // Food - Easy (Bonus)
    addQuestion("Which Guyanese sweet is made from coconut and sugar and shaped into a pyramid?",
        "Mithai","Parsad","Toolum","Coconut bake",
        2, genreFood, Easy, 1);

    // Food - Medium (Normal)
    addQuestion("Cassareep is derived from which root vegetable?",
        "Sweet potato","Eddoe","Cassava","Yam",
        2, genreFood, Medium, 0);

    addQuestion("Which Guyanese dish consists of split peas cooked with pig tails and vegetables?",
        "Dhal","Peas soup","Garlic pork","Dal puri",
        1, genreFood, Medium, 0);

    addQuestion("What is the name of the Guyanese fried dough commonly eaten at breakfast?",
        "Bake","Barra","Doubles","Fry bake",
        3, genreFood, Medium, 0);

    addQuestion("Which spice blend is most associated with Guyanese curry?",
        "Garam masala","Geera and turmeric","Curry powder","Masala mix",
        1, genreFood, Medium, 0);

    addQuestion("Garlic pork is a dish most associated with which Guyanese ethnic community?",
        "African","Indian","Portuguese","Amerindian",
        2, genreFood, Medium, 0);

    addQuestion("What is pholourie made from?",
        "Cassava flour","Split pea flour","Wheat flour","Corn flour",
        1, genreFood, Medium, 0);

    addQuestion("Which Guyanese drink is made from fermented corn or cassava?",
        "Mauby","Swank","Paiwari","Sorrel",
        2, genreFood, Medium, 0);

    // Food - Medium (Bonus)
    addQuestion("What is the name of the Indian sweet commonly made during Diwali in Guyana?",
        "Barfi","Parsad","Halwa","Gulab jamun",
        1, genreFood, Medium, 1);

    // Food - Hard (Normal)
    addQuestion("Which Amerindian people are most associated with the creation of cassareep?",
        "Macushi","Arawak","Carib","Wapishana",
        1, genreFood, Hard, 0);

    addQuestion("What is the Guyanese term for a dish of boiled and fried plantains served with saltfish?",
        "Foo foo","Metemgee","Boulanger","Plantain cook-up",
        0, genreFood, Hard, 0);

    addQuestion("Dal puri roti is filled with ground split peas seasoned primarily with which spice?",
        "Cumin (geera)","Turmeric","Coriander","Fenugreek",
        0, genreFood, Hard, 0);

    addQuestion("Which fruit is the base of the popular Guyanese black cake?",
        "Prunes and currants","Mango and papaya","Tamarind and lime","Soursop and guava",
        0, genreFood, Hard, 0);

    addQuestion("What is the traditional Amerindian fermented drink made from cassava called?",
        "Sorrel","Swank","Paiwari","Mauby",
        2, genreFood, Hard, 0);

    addQuestion("Which cooking technique makes Guyanese style chicken curry distinct from others?",
        "Slow roasting","Caramelising sugar first","Browning the meat in oil and spices dry","Steaming in banana leaf",
        2, genreFood, Hard, 0);

    addQuestion("Toolum is a traditional Guyanese sweet made from molasses and which other key ingredient?",
        "Coconut","Peanut","Cassava","Plantain",
        0, genreFood, Hard, 0);

    // Food - Hard (Bonus)
    addQuestion("What is the name of the Guyanese dish made from cow heel, split peas and dumplings?",
        "Souse","Cow heel soup","Black pudding stew","Tripe soup",
        1, genreFood, Hard, 1);

    // Holidays - Easy (Normal)
    addQuestion("Which holiday celebrates the emancipation of enslaved Africans in Guyana?",
        "Republic Day","Emancipation Day","Freedom Day","Independence Day",
        1, genreHolidays, Easy, 0);

    addQuestion("On which date does Guyana celebrate its Independence Day?",
        "May 26","May 28","February 23","August 1",
        0, genreHolidays, Easy, 0);

    addQuestion("Diwali is a festival celebrated mainly by which ethnic group in Guyana?",
        "African Guyanese","Amerindians","Indo-Guyanese","Portuguese Guyanese",
        2, genreHolidays, Easy, 0);

    addQuestion("What is the name of the Muslim festival celebrated at the end of Ramadan?",
        "Eid ul Adha","Eid ul Fitr","Youman Nabi","Milad",
        1, genreHolidays, Easy, 0);

    addQuestion("Mashramani is celebrated on which date?",
        "January 1","February 23","May 26","August 1",
        1, genreHolidays, Easy, 0);

    addQuestion("Which festival is known as the festival of lights?",
        "Holi","Eid","Diwali","Phagwah",
        2, genreHolidays, Easy, 0);

    addQuestion("Phagwah is another name for which Hindu festival?",
        "Diwali","Holi","Navratri","Eid",
        1, genreHolidays, Easy, 0);

    // Holidays - Easy (Bonus)
    addQuestion("What does Mashramani mean in an Amerindian language?",
        "Celebration of freedom","Celebration after communal work","Festival of harvest","Day of the republic",
        1, genreHolidays, Easy, 1);

    // Holidays - Medium (Normal)
    addQuestion("Which Amerindian heritage event is celebrated annually in Guyana in September?",
        "Amerindian Day","Heritage Day","Paiwari Festival","Amerindian Heritage Month",
        3, genreHolidays, Medium, 0);

    addQuestion("Youman Nabi commemorates which event in Islam?",
        "End of Ramadan","Birth of Prophet Muhammad","Night of Power","Day of Sacrifice",
        1, genreHolidays, Medium, 0);

    addQuestion("What type of event is central to Mashramani celebrations?",
        "Boat racing","Costume parade and float competition","Cricket match","Religious ceremony",
        1, genreHolidays, Medium, 0);

    addQuestion("Which colour powder is thrown during Phagwah celebrations?",
        "Blue and gold","Red and green","Abeer (mixed bright colours)","White only",
        2, genreHolidays, Medium, 0);

    addQuestion("Eid ul Adha commemorates which event in Islamic tradition?",
        "End of Ramadan","Prophet's birthday","Abraham's willingness to sacrifice his son","The night journey",
        2, genreHolidays, Medium, 0);

    addQuestion("What is the name of the traditional African drum festival held in Guyana?",
        "Kweh Kweh","Comfa","Queh Queh","Cumfa",
        2, genreHolidays, Medium, 0);

    addQuestion("On which date is Emancipation Day observed in Guyana?",
        "June 1","July 4","August 1","September 1",
        2, genreHolidays, Medium, 0);

    // Holidays - Medium (Bonus)
    addQuestion("Kweh Kweh is a traditional ceremony associated with which event?",
        "Funerals","Harvest","Weddings","Coming of age",
        2, genreHolidays, Medium, 1);

    // Holidays - Hard (Normal)
    addQuestion("In what year was the first Mashramani officially celebrated?",
        "1966","1968","1970","1972",
        2, genreHolidays, Hard, 0);

    addQuestion("Which act of the Guyanese government formally made Emancipation Day a public holiday?",
        "National Holidays Act 1975","Public Holidays Act 1971","Emancipation Act 1985","Republic Act 1970",
        0, genreHolidays, Hard, 0);

    addQuestion("Which religious group in Guyana observes the Hosay festival?",
        "Sunni Muslims","Shi'a Muslims","Hindu","Sufi",
        1, genreHolidays, Hard, 0);

    addQuestion("The Guyanese tradition of Comfa is rooted in which culture?",
        "Indian","Amerindian","African","Portuguese",
        2, genreHolidays, Hard, 0);

    addQuestion("Which Guyanese festival involves the lighting of deyas (clay lamps)?",
        "Phagwah","Eid","Diwali","Hosay",
        2, genreHolidays, Hard, 0);

    addQuestion("What is the significance of February 23 in Guyana?",
        "Independence Day","Emancipation Day","Republic Day","Arrival Day",
        2, genreHolidays, Hard, 0);

    addQuestion("Indian Arrival Day in Guyana commemorates the arrival of the first indentured labourers in which year?",
        "1835","1838","1845","1850",
        2, genreHolidays, Hard, 0);

    // Holidays - Hard (Bonus)
    addQuestion("Which year was Indian Arrival Day officially made a public holiday in Guyana?",
        "1990","1993","1996","2000",
        1, genreHolidays, Hard, 1);

    // Landmarks - Easy (Normal)
    addQuestion("What is the name of the famous waterfall located in the Potaro-Siparuni region?",
        "Orinduik Falls","Marshall Falls","Kaieteur Falls","Amatuk Falls",
        2, genreLandmarks, Easy, 0);

    addQuestion("What is the name of Guyana's parliament building?",
        "State House","Parliament Building","Public Buildings","National Assembly Hall",
        2, genreLandmarks, Easy, 0);

    addQuestion("What colour is the Demerara Harbour Bridge painted?",
        "Red","Blue","Grey","Green",
        2, genreLandmarks, Easy, 0);

    addQuestion("St George's Cathedral in Georgetown is notable for being made of what material?",
        "Stone","Brick","Concrete","Hardwood",
        3, genreLandmarks, Easy, 0);

    addQuestion("Which landmark serves as the official residence of the President of Guyana?",
        "Parliament Building","State House","Castellani House","Office of the President",
        1, genreLandmarks, Easy, 0);

    addQuestion("Stabroek Market is located in which city?",
        "Linden","New Amsterdam","Bartica","Georgetown",
        3, genreLandmarks, Easy, 0);

    addQuestion("What type of structure is the Umana Yana in Georgetown?",
        "A church","A government office","A traditional Amerindian thatched building","A museum",
        2, genreLandmarks, Easy, 0);

    // Landmarks - Easy (Bonus)
    addQuestion("What is the name of the famous clock tower at Stabroek Market?",
        "Victoria Tower","Stabroek Clock","Iron Clock Tower","Market Steeple",
        2, genreLandmarks, Easy, 1);

    // Landmarks - Medium (Normal)
    addQuestion("Kaieteur Falls drops approximately how many times higher than Niagara Falls?",
        "Two times","Three times","Four times","Five times",
        3, genreLandmarks, Medium, 0);

    addQuestion("What is Castellani House used for today?",
        "President's residence","National art gallery","Museum of history","Government offices",
        1, genreLandmarks, Medium, 0);

    addQuestion("The Demerara Harbour Bridge is one of the world's longest what?",
        "Suspension bridges","Pontoon bridges","Cable-stay bridges","Arch bridges",
        1, genreLandmarks, Medium, 0);

    addQuestion("Which Amerindian word gives Kaieteur Falls its name, relating to what legend?",
        "A chief who paddled over the falls","A warrior who defeated enemies","A god who guards the water","A woman who leapt into the falls",
        0, genreLandmarks, Medium, 0);

    addQuestion("In which year was St George's Cathedral completed?",
        "1889","1899","1910","1920",
        1, genreLandmarks, Medium, 0);

    addQuestion("What does Umana Yana mean in the Wai Wai language?",
        "House of all peoples","Meeting place of nations","Sacred gathering place","Home of the spirits",
        0, genreLandmarks, Medium, 0);

    addQuestion("Which Georgetown building served as the venue for the 1972 Non-Aligned Summit?",
        "State House","Parliament Building","Umana Yana","Pegasus Hotel",
        2, genreLandmarks, Medium, 0);

    // Landmarks - Medium (Bonus)
    addQuestion("What is the name of the botanical gardens in Georgetown that also houses a zoo?",
        "National Park","Promenade Gardens","Georgetown Botanical Gardens","Surama Gardens",
        2, genreLandmarks, Medium, 1);

    // Landmarks - Hard (Normal)
    addQuestion("Who designed the Public Buildings (Parliament) of Guyana?",
        "Sir Walter Raleigh","Joseph Hadfield","Robert Weir","Thomas Wiblin",
        1, genreLandmarks, Hard, 0);

    addQuestion("In what year was the Demerara Harbour Bridge officially opened?",
        "1968","1974","1978","1983",
        1, genreLandmarks, Hard, 0);

    addQuestion("What is the geological feature that makes Kaieteur Falls powerful despite its width?",
        "Its underground source","The volume of the Potaro River combined with the sheer drop","Glacial meltwater","Tidal influence",
        1, genreLandmarks, Hard, 0);

    addQuestion("Which architect is credited with the design of St George's Cathedral?",
        "Sir Arthur Blomfield","Cesar Pelli","Norman Foster","Edwin Lutyens",
        0, genreLandmarks, Hard, 0);

    addQuestion("The Stabroek Market building was constructed primarily in which century?",
        "17th century","18th century","19th century","20th century",
        2, genreLandmarks, Hard, 0);

    addQuestion("What is the name of the heritage fort ruins found in the Essequibo river?",
        "Fort Nassau","Fort Kyk-Over-Al","Fort Wellington","Fort Zeelandia",
        1, genreLandmarks, Hard, 0);

    addQuestion("Orinduik Falls lies on the border of Guyana and which other country?",
        "Venezuela","Suriname","Brazil","Colombia",
        2, genreLandmarks, Hard, 0);

    // Landmarks - Hard (Bonus)
    addQuestion("What type of rock formation makes Orinduik Falls unique compared to Kaieteur?",
        "Granite","Limestone","Jasper","Sandstone",
        2, genreLandmarks, Hard, 1);

    // Sports - Easy (Normal)
    addQuestion("Which sport is considered the most popular in Guyana?",
        "Football","Basketball","Cricket","Athletics",
        2, genreSports, Easy, 0);

    addQuestion("Guyana is a member of which regional cricket board?",
        "ICC Americas","Cricket West Indies","Caribbean Cricket Board","WICB",
        1, genreSports, Easy, 0);

    addQuestion("What is the name of Guyana's national cricket stadium?",
        "Bourda Oval","National Stadium","Providence Stadium","Georgetown Cricket Ground",
        2, genreSports, Easy, 0);

    addQuestion("Which Guyanese cricketer is famous for his record-breaking Test innings?",
        "Carl Hooper","Rohan Kanhai","Clive Lloyd","Lance Gibbs",
        2, genreSports, Easy, 0);

    addQuestion("In which city is Providence Stadium located?",
        "Linden","New Amsterdam","East Bank Demerara","Georgetown",
        3, genreSports, Easy, 0);

    addQuestion("Guyana competes regionally in cricket as part of which team?",
        "Caribbean XI","West Indies","Guyana Jaguars","CARICOM XI",
        1, genreSports, Easy, 0);

    addQuestion("Which sport does Guyanese athlete Aliann Pompey compete in?",
        "Swimming","Cycling","Athletics (sprinting)","Boxing",
        2, genreSports, Easy, 0);

    // Sports - Easy (Bonus)
    addQuestion("What colour are the Guyana Jaguars' One-Day cricket jerseys?",
        "Blue and gold","Red and black","Green and yellow","Maroon and gold",
        0, genreSports, Easy, 1);

    // Sports - Medium (Normal)
    addQuestion("Which Guyanese cricketer captained the West Indies and is celebrated as a great leader?",
        "Rohan Kanhai","Lance Gibbs","Clive Lloyd","Carl Hooper",
        2, genreSports, Medium, 0);

    addQuestion("Lance Gibbs is famous for which aspect of cricket?",
        "Fast bowling","Opening batting","Off-spin bowling","Wicket keeping",
        2, genreSports, Medium, 0);

    addQuestion("Which Guyanese boxer won a Commonwealth Games gold medal?",
        "Andrew Lewis","Lennox Cush","Michael Parris","Mahendra Nagamootoo",
        0, genreSports, Medium, 0);

    addQuestion("Guyana hosted matches for which major cricket tournament at Providence Stadium?",
        "ICC Cricket World Cup 2007","ICC T20 World Cup 2010","Champions Trophy 2002","ICC World Cup 1983",
        0, genreSports, Medium, 0);

    addQuestion("Which Guyanese athlete competed in the 400m at multiple Olympic Games?",
        "James Gracie","Aliann Pompey","Winston George","Compton Caesar",
        1, genreSports, Medium, 0);

    addQuestion("What is the name of Guyana's domestic first-class cricket team?",
        "Guyana Warriors","Guyana Amazon Warriors","Guyana Jaguars","Guyana Harpy Eagles",
        2, genreSports, Medium, 0);

    addQuestion("Rohan Kanhai is best remembered for which unique batting style?",
        "Switch hitting","Falling sweep shot","Reverse sweep","Paddle scoop",
        1, genreSports, Medium, 0);

    // Sports - Medium (Bonus)
    addQuestion("In which year did Guyana's Providence Stadium host its first international cricket match?",
        "2005","2006","2007","2008",
        2, genreSports, Medium, 1);

    // Sports - Hard (Normal)
    addQuestion("What world record did Lance Gibbs hold for many years?",
        "Most Test runs","Most Test wickets","Most Test catches","Fastest Test century",
        1, genreSports, Hard, 0);

    addQuestion("Which Guyanese cricketer scored 256 runs in a Test innings against India in 1958?",
        "Clive Lloyd","Lance Gibbs","Rohan Kanhai","Basil Butcher",
        2, genreSports, Hard, 0);

    addQuestion("Andrew Lewis won the WBA world title in which boxing weight class?",
        "Featherweight","Lightweight","Light welterweight","Welterweight",
        2, genreSports, Hard, 0);

    addQuestion("Guyana's national football team is nicknamed what?",
        "The Golden Jaguars","The Green Machine","The Rupununi Rangers","The Demerara Eagles",
        0, genreSports, Hard, 0);

    addQuestion("Which year did the Guyana Amazon Warriors first win the Caribbean Premier League?",
        "2013","2016","2019","2021",
        2, genreSports, Hard, 0);

    addQuestion("Clive Lloyd captained the West Indies to back-to-back World Cup victories in which years?",
        "1975 and 1979","1979 and 1983","1975 and 1983","1983 and 1987",
        0, genreSports, Hard, 0);

    addQuestion("Which Guyanese cyclist is known for competing in the Tour de France-level Caribbean races?",
        "Raynauth Jeffrey","Paul Choo-Wee-Nam","Randolph Kirton","Matthew Snagg",
        0, genreSports, Hard, 0);

    // Sports - Hard (Bonus)
    addQuestion("How many Test wickets did Lance Gibbs take in his career, a record at the time of his retirement?",
        "289","307","309","325",
        2, genreSports, Hard, 1);
}

// Randomize question order

void quesRandom(int arr[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j   = rand() % (i + 1);
        int tmp = arr[i];
        arr[i]  = arr[j];
        arr[j]  = tmp;
    }
}

// Collects correct genre and difficulty of questions from question bank
int filterQuestions(Topic t, Difficulty d, int isBonus, int out[], int outSize) {
    int found = 0;
    for (int i = 0; i < qcount && found < outSize; i++) {
        int topicMatch = (t == genreRandom) || (qbank[i].topic == t);
        if (topicMatch && qbank[i].difficulty == d && qbank[i].isBonus == isBonus)
            out[found++] = i;
    }
    return found;
}

int askQuestion(Question *q, int timeLimit) {

    printf("\n  %s\n\n", q->question);

    printf(" A. %s\n", q->option[0]);
    printf(" B. %s\n", q->option[1]);
    printf(" C. %s\n", q->option[2]);
    printf(" D. %s\n", q->option[3]);

    printf("\nYou have %d seconds. Enter answer (A-D): ", timeLimit);
    fflush(stdout);

    time_t start = time(NULL);

    char answer;

    while (1) {

        if (difftime(time(NULL), start) >= timeLimit) {
            printf("\nTime's up!\n");
            return 0;
        }

        if (scanf(" %c", &answer) == 1) {

            // Convert lowercase to uppercase
            if (answer >= 'a' && answer <= 'd')
                answer = answer - 32;

            if (answer >= 'A' && answer <= 'D')
                break;

            printf("Pick A-D: ");
        }
        else {
            clear_input_buffer();
        }
    }

    if (difftime(time(NULL), start) >= timeLimit) {
        printf("\nTime's up!\n");
        return 0;
    }

    int selected = answer - 'A';

    if (selected == q->correct) {
        printf("Correct!\n");
        return 1;
    }

    printf("Wrong! The answer was: %c. %s\n",
           'A' + q->correct,
           q->option[q->correct]);
    return 0;
}

// Save player's score
void saveScore(Player *p) {
    // Update score history
    if (playerHistoryCount < playerHistory) {
        scoreHistory[playerHistoryCount++] = p->score;
    } else {
        for (int i = 0; i < playerHistory - 1; i++)
            scoreHistory[i] = scoreHistory[i + 1];
        scoreHistory[playerHistory - 1] = p->score;
    }

    // Update leaderboard
    if (lbCount < 10) {
        strncpy(leaderboard[lbCount].name, p->name, playerNameLength - 1);
        leaderboard[lbCount].score = p->score;
        lbCount++;
    } else if (p->score > leaderboard[lbCount - 1].score) {
        strncpy(leaderboard[lbCount - 1].name, p->name, playerNameLength - 1);
        leaderboard[lbCount - 1].score = p->score;
    }

    // Sort descending so rank 1 is always index 0
    for (int i = 0; i < lbCount - 1; i++)
        for (int j = i + 1; j < lbCount; j++)
            if (leaderboard[j].score > leaderboard[i].score) {
                LeaderboardInfo tmp = leaderboard[i];
                leaderboard[i] = leaderboard[j];
                leaderboard[j] = tmp;
            }
}

// Save data to file
void saveToFile(Player *p) {
    FILE *lb = fopen("leaderboard.dat", "w");
    if (lb) {
        fprintf(lb, "%d\n", lbCount);
        for (int i = 0; i < lbCount; i++)
            fprintf(lb, "%s\n%d\n", leaderboard[i].name, leaderboard[i].score);
        fclose(lb);
    }

    FILE *hist = fopen("history.dat", "w");
    if (hist) {
        fprintf(hist, "%s\n", p->name);
        fprintf(hist, "%d\n", playerHistoryCount);
        for (int i = 0; i < playerHistoryCount; i++)
            fprintf(hist, "%d\n", scoreHistory[i]);
        fclose(hist);
    }
}

// Game Leaderboard
void loadFromFile(Player *p) {
    FILE *lb = fopen("leaderboard.dat", "r");
    if (lb) {
        fscanf(lb, "%d\n", &lbCount);
        for (int i = 0; i < lbCount; i++) {
            fgets(leaderboard[i].name, playerNameLength, lb);
            leaderboard[i].name[strcspn(leaderboard[i].name, "\n")] = '\0';
            fscanf(lb, "%d\n", &leaderboard[i].score);
        }
        fclose(lb);
    }

    FILE *hist = fopen("history.dat", "r");
    if (hist) {
        fgets(p->name, playerNameLength, hist);
        p->name[strcspn(p->name, "\n")] = '\0';
        fscanf(hist, "%d\n", &playerHistoryCount);
        for (int i = 0; i < playerHistoryCount; i++)
            fscanf(hist, "%d\n", &scoreHistory[i]);
        fclose(hist);
    }
}

// Topic picker
Topic chooseTopic(void) {
    int choice;
    printf("\n\tChoose a Genre\n");
    printf("  1. History\n");
    printf("  2. Geography\n");
    printf("  3. Food\n");
    printf("  4. Holidays & Festivals\n");
    printf("  5. Landmarks\n");
    printf("  6. Sports\n");
    printf("  7. Random\n");
    printf("Enter choice (1-7): ");

    while (scanf("%d", &choice) != 1 || choice < 1 || choice > 7) {
        clear_input_buffer();
        printf("Invalid. Enter 1-7: ");
    }
    clear_input_buffer();
    return (Topic)(choice - 1);
}

// Difficulty picker
Difficulty chooseDifficulty(void) {
    int choice;
    printf("\n\tChoose Difficulty\n");
    printf("  1. Easy   (30 seconds per question)\n");
    printf("  2. Medium (20 seconds per question)\n");
    printf("  3. Hard   (15 seconds per question)\n");
    printf("Enter choice (1-3): ");

    while (scanf("%d", &choice) != 1 || choice < 1 || choice > 3) {
        clear_input_buffer();
        printf("Invalid. Enter 1-3: ");
    }
    clear_input_buffer();
    return (Difficulty)(choice - 1);
}

// Start game
void startGame(Player *p) {
    p->genre     = chooseTopic();
    p->diff      = chooseDifficulty();
    p->score     = 0;
    p->remainingLives = maxLives;

    int timeLimit = (p->diff == Easy) ? 30 : (p->diff == Medium) ? 20 : 15;

    int pool[maxGameQuestions];
    int poolSize = filterQuestions(p->genre, p->diff, 0, pool, maxGameQuestions);

    if (poolSize < roundQuestions) {
        printf("Not enough questions for that genre and difficulty.\n");
        printf("Need %d, only %d available. Try another combination.\n",
               roundQuestions, poolSize);
        return;
    }

    quesRandom(pool, poolSize);
    int allCorrect = 1;

    printf("\n________________________________________\n");
    printf("            ROUND START!\n");
    printf("___________________________________________\n");

    for (int i = 0; i < roundQuestions; i++) {
        printf("\n___________________________________________\n");
        printf("  Question %d/%d  |  Score: %d  |  Lives: %d\n",
               i + 1, roundQuestions, p->score, p->remainingLives);
        printf("______________________________________________\n");

        int result = askQuestion(&qbank[pool[i]], timeLimit);

        if (result) {
            p->score += points;
            printf("Score: %d\n", p->score);
        } else {
            allCorrect = 0;
            p->remainingLives--;
            printf("Lives remaining: %d\n", p->remainingLives);
            if (p->remainingLives == 0) {
                printf("\n_________________________________________\n");
                printf("  GAME OVER!  Final Score: %d\n", p->score);
                printf("_____________________________________________\n");
                saveScore(p);
                return;
            }
        }
    }

    if (allCorrect) {
        printf("\n____________________________________________\n");
        printf("  AMAZING ROUND!\n");
        printf("  Bonus Question!\n");
        printf("  Bonus Questions are worth %d points. No life lost if wrong.\n", bonusPoints);
        printf("_______________________________________________\n");

        int bpool[maxGameQuestions];
        int bsize = filterQuestions(p->genre, p->diff, 1, bpool, maxGameQuestions);

        if (bsize == 0) {
            printf("(No bonus question available.)\n");
        } else {
            quesRandom(bpool, bsize);
            printf("\n  BONUS  |  Score: %d\n", p->score);

            int result = askQuestion(&qbank[bpool[0]], timeLimit);
            if (result) {
                p->score += bonusPoints;
                printf("Bonus Correct! Score: %d\n", p->score);
            } else {
                printf("Bonus Incorrect. No lives lost.\n");
            }
        }
    } else {
        printf("\nYou needed all %d correct to unlock the bonus question.\n",
               roundQuestions);
    }

    printf("\n_________________________________________\n");
    printf("  ROUND OVER!  Final Score: %d\n", p->score);
    printf("_____________________________________________\n");
    saveScore(p);
}

// Display top 10 scores on Leader Board
void showLeaderboard(void) {
    printf("\n________________________________________\n");
    printf("             LEADERBOARD\n");
    printf("___________________________________________\n");
    if (lbCount == 0) { printf("  No scores yet!\n"); return; }
    for (int i = 0; i < lbCount; i++)
        printf("  %2d.  %-20s  %d pts\n",
               i + 1, leaderboard[i].name, leaderboard[i].score);
}

// User score history
void showHistory(Player *p) {
    printf("\n____________________________________________________\n");
    printf("      LAST %d SCORES  -  %s\n", playerHistory, p->name);
    printf("_______________________________________________________\n");
    if (playerHistoryCount == 0) { printf("  No games played yet!\n"); return; }
    for (int i = 0; i < playerHistoryCount; i++)
        printf("  Game %d:  %d pts\n", i + 1, scoreHistory[i]);
}

// Set player's name
void setName(Player *p) {
    printf("Enter your name: ");
    fflush(stdout);
    clear_input_buffer();
    if (fgets(p->name, playerNameLength, stdin))
        p->name[strcspn(p->name, "\n")] = '\0';
    printf("Name set to: %s\n", p->name);
}

// Display rules of the game and how to play
void howToPlay(void) {
    printf("\n___________________________________________\n");
    printf("             HOW TO PLAY GUYQUIZ\n");
    printf("____________________________________________\n");
    printf("  1. Pick a genre and difficulty.\n");
    printf("  2. Answer %d questions against the clock.\n", roundQuestions);
    printf("     Easy: 30s | Medium: 20s | Hard: 15s\n");
    printf("  3. Correct answer  = +%d points.\n", points);
    printf("  4. Wrong or timeout = lose 1 life.\n");
    printf("  5. You start with %d lives.\n", maxLives);
    printf("  6. Lose all lives = Game Over.\n");
    printf("  7. Get ALL %d right = 1 bonus question!\n", roundQuestions);
    printf("     Bonus correct = +%d points.\n", bonusPoints);
    printf("     Wrong bonus answer = no life lost.\n");
    printf("___________________________________________\n");
}

int main(void) {
    srand((unsigned)time(NULL));
    questionBank();

    Player player;
    memset(&player, 0, sizeof(player));

    loadFromFile(&player);

    printf("Enter your name to play: ");
    fgets(player.name, playerNameLength, stdin);
    player.name[strcspn(player.name, "\n")] = '\0';

    if (strlen(player.name) == 0) {
    strcpy(player.name, "Player");
    }

    int choice;

    while (1) {
        printf("\n________________________________________\n");
        printf("       WELCOME TO GUYANA QUIZ!\n");
        printf("___________________________________________\n");
        printf("  Player: %s\n", player.name);
        printf("____________________________________________\n");
        printf("  1. Start Game\n");
        printf("  2. Leaderboard\n");
        printf("  3. Score History\n");
        printf("  4. Change Name\n");
        printf("  5. How to Play\n");
        printf("  6. Exit\n");
        printf("______________________________________________\n");
        printf("Enter choice (1-6): ");

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid entry. Enter 1-6.\n");
            continue;
        }
        
        clear_input_buffer();

        switch (choice) {
            case 1: startGame(&player);   break;
            case 2: showLeaderboard();    break;
            case 3: showHistory(&player); break;
            case 4: setName(&player);     break;
            case 5: howToPlay();          break;
            case 6:
                saveToFile(&player);
                printf("Thank you for playing Guyana Quiz Game!");
                exit(0);
            default:
                printf("Invalid choice. Please Enter Choice from 1-6.\n");
        }
    }
    return 0;
}