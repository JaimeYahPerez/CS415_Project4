# CS415_Project4

## Student Info

Names: Jamie Yah-Parez, Jose Gallegos <br>
Github Link: https://github.com/JaimeYahPerez/CS415_Project4 <br>

## Collaboration and Resources

jaime: I heavily refered to the implementations of the greedy algorithms we had covered in class for task 2. Regarding the signature task, I did research for an approach using ai. This is further discussed in AI Usage<br>

Jose: I referended cpprefence and geeksforgeeks for info regarding basic implementations of the various greedy functions we worked on. For getting k-values that were prime for the hashing function, I used a Compoasso's website which has searchable and large prime numbers. <br>
https://cppreference.com/ <br>
https://www.geeksforgeeks.org/dsa/greedy-algorithms/ <br>
http://compoasso.free.fr/primelistweb/page/prime/liste_online_en.php<br>

## AI Usage

Jaime I prompted ChatGPT 5.6 Luna to get ideas to work with and begin development. After discussing with the professor about the validity of our approach, I further continued developments with GPT 5.6 Luna for the signature task. The usage of AI was limited to only the signature task.
https://chatgpt.com/share/e/6b1a5c04-6460-83e8-bf8c-5d2e19c7c311 <br>

Jose: To further develop the signature project, I prompted GPT 5.6-Luna to help get more functionality out of the prototype. <br>
https://chatgpt.com/share/e/6b1a28a5-dc80-83e8-bfcc-436fa69fcd50 <br> 

Within searching up material regarding the project using Google Search, there was some info used that was generated with Google's AI search tools. Any generated responses used were towards further assiance in understanding how to call utlize functions from c++ libraries or visualizng dummy data on the various algorithm behaviors.

The main files surrounding the signature task that were generated with AI were the test data files p11-p18, including all files under the signature data folder. Additionally, files built with the assistance of ai include coordinates, distance_penalty, signature compare, and the bash and make files. Core files were specifically left untouched by ai during the signature task development.

## Testing

For the first portion of the project, please change the int hashValue to the optimal value we left commented (8000009) for any of the large value files such as p08.

For running the Tasks 1 and 2:

make clean

make

./p3 (# of your choice for the file)

For running our signature project

make clean

make -f signature.mk clean_signature

make -f signature.mk 

./signature_compare (file numbers 00, 11-17) (lambda of choice as float)

example

./signature_compare 17 0.20



