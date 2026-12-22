// Конкатенация строк

new wa : string = "Добрый"
$echo $"".join(wa + "," + " " + "день")


// Троичная логика и условные выражения

new co : kleene = maybe & true | false

if co run {
    $echo "true"

} else if 0 == co run {
    if 1 == 0 run $echo "how?"

    else run $echo "maybe"

} else run $echo "false"


/* --- */


$out "Пожалуйста, введите число: "
new i : int = int : $in;
/\*
\*   тип : ... - явное приведение к типу
\*   ... : тип - ... имеет (относится к) этот тип
\*/

if i > 10 run {
    if (i < 30) & (i > 20) run
        $echo "20"

    else run
        $echo "Больше 10"

} else run {
    if i == 10 run $echo "10" else run $echo "Меньше 10"
}


// Рекурсия

$echo "факториал" /* факториал числа */

    f(x : int) -> int { //function inition
    if (x == 0) run {
        return 1

    } else run {
        return x \* $f x - 1
    }
}

$echo $f 5


// Циклы

$echo "Пожалуйста, введите число: "

new i : int = int : $in
new j : int = 0

while i >= 0 run {
    i--

    if i > 10 run breakdance

    $echo i
    j += i

    while j > 0 run $echo j--
}

$echo "Цикл завершён"



# OOP without bills | structures and methods

//structure
Person
{
    .name : string
    .age : uint8
}

personConstruct(name : string, age : uint8)
{
    return Person{name, age}
}

new personFromStructure : Person = Person{"Yuyu", 17}
new personFromConstructor : Person = $personConstruct("Yuyu", 17)

//templates and clarifications
Vector
{
    .size : uint64
    .capacity : uint64
    .items : ptr
    .type : TypeName
}

Vector : \_\_index(vector : Vector, index : uint64)
{
    return (vector.items+index)?vector.type
}

Vector : push(vector : Vector, elementPtr : ptr)
{
    // будем считать, что size + 1 <= capacity
    (vector.items + vector.size \* $sizeof vector.type) = elementPtr ? vector.type
    vector.size++
}

Vector!Int32
{
    .type : TypeName = int32 // в enum TypeName лежат все типы и структуры
}

Vector!Float
{
    .type : Typename = float
}

// также можно

Vector {...} !Int32 {...}

// тогда

Vector!Int32

// наследование

Rectangle
{
    .dots : Vector2!Float
}

// наследование также наследует уточнения
Vector : Vector2
{

}

// синтаксис
struct.field
item, item
template!clarification

new num : int = 45678
new ptr : \*int = &num
/\*
\*         иниц указателя
\*                 адрес
\*/

$echo ptr?
//    разыменовывание указателя

//или

new x : int32 = ...
new xptr : ptr = &x //ptr ~ uint64 but has it's own logic

x == xptr?int32 //xptr ? int32
/\*                      берём необходимое количество байт и приводим к этому типу
\*                идём по этому адресу
\*/

